/* SPDX-License-Identifier: MIT OR Apache-2.0 */
/* Decoder buffers are imported as external textures. A GPU pass normalizes
 * crop/transform/colour into the caller's SDR or floating point texture.
 * No CPU map/read/upload.
 * Resources are scoped to this call, so context loss never leaves cached names. */
#include "video_internal.h"
#include <EGL/egl.h>
#include <EGL/eglext.h>
#include <GLES3/gl3.h>

#include <GLES2/gl2ext.h>
#include <math.h>
#include <native_buffer/native_buffer.h>
#include <string.h>

static GLuint shader(GLenum kind, const char *source) {
    GLuint s = glCreateShader(kind);
    if (!s)
        return 0;
    glShaderSource(s, 1, &source, NULL);
    glCompileShader(s);
    GLint ok = 0;
    glGetShaderiv(s, GL_COMPILE_STATUS, &ok);
    if (!ok) {
        glDeleteShader(s);
        return 0;
    }
    return s;
}
static const char *vertex =
    "#version 300 es\n"
    "out vec2 coord; void main(){vec2 p=vec2((gl_VertexID<<1)&2,gl_VertexID&2);"
    "coord=p;gl_Position=vec4(p*2.-1.,0.,1.);}";
static const char *fragment =
    "#version 300 es\n#extension GL_OES_EGL_image_external_essl3 : require\n"
    "precision highp float; uniform highp samplerExternalOES source; in vec2 coord; out vec4 color;"
    "uniform int rotation, flips, transfer, gamut, outputMode; uniform vec2 crop, codedRange;"
    "uniform float referenceWhite, hlgPeak;"
    "vec3 linearize(vec3 x){if(outputMode!=1)x=clamp(x,0.,1.);"
    "if(transfer==1){vec3 p=pow(clamp(x,0.,1.),vec3(1./78.84375));return "
    "10000.*pow(max(p-.8359375,0.)/(18.8515625-18.6875*p),vec3(1./.1593017578125));}"
    "vec3 magnitude=abs(x);if(transfer==2)return sign(x)*"
    "mix((exp((magnitude-.55991073)/.17883277)+.28466892)/12.,magnitude*magnitude/3.,"
    "lessThanEqual(magnitude,vec3(.5)));"
    "if(transfer==4)return x;return sign(x)*"
    "mix(pow((magnitude+.055)/1.055,vec3(2.4)),magnitude/"
    "12.92,lessThanEqual(magnitude,vec3(.04045)));}"
    "void main(){vec2 uv=coord; if(rotation==1)uv=vec2(coord.y,1.-coord.x);"
    "else if(rotation==2)uv=1.-coord;else if(rotation==3)uv=vec2(1.-coord.y,coord.x);"
    "if(flips==1)uv.x=1.-uv.x;else if(flips==2)uv.y=1.-uv.y;"
    "vec4 pixel=texture(source,uv*crop); vec3 rgb=(pixel.rgb-codedRange.x)*codedRange.y;"
    "if(transfer!=0){rgb=linearize(rgb);"
    "if(transfer==2){float "
    "y=dot(rgb,gamut==2?vec3(.22897456,.69173852,.07928691):"
    "gamut==1?vec3(.2627,.678,.0593):vec3(.2126,.7152,.0722));"
    "float gamma=hlgPeak>2000.?1.2*pow(1.111,log2(hlgPeak/1000.)):"
    "1.2+.42*log(hlgPeak/1000.)/log(10.);"
    "rgb*=hlgPeak*pow(max(y,0.),gamma-1.);}"
    "if(gamut==2)rgb=mat3(1.22494018,-.04205695,-.01963755,-.22494018,1.04205695,-.07863605,0.,0.,"
    "1.09827360)*rgb;"
    "else "
    "if(gamut==1)rgb=mat3(1.660491,-.124550,-.018151,-.587641,1.132900,-.100579,-.072850,-.008349,"
    "1.118730)*rgb;"
    "if(transfer==1||transfer==2){"
    "if(outputMode==1)rgb/=referenceWhite;"
    "else {float y=max(dot(rgb,vec3(.2126,.7152,.0722)),0.)/referenceWhite;"
    "float w=hlgPeak/referenceWhite;rgb*=(1.+y/(w*w))/((1.+y)*referenceWhite);}}"
    "if(outputMode!=1)rgb=clamp(rgb,0.,1.);"
    "vec3 magnitude=abs(rgb);rgb=sign(rgb)*mix(1.055*pow(magnitude,vec3(1./"
    "2.4))-.055,12.92*magnitude,lessThanEqual(magnitude,vec3(.0031308)));}"
    "if(outputMode!=1)rgb=clamp(rgb,0.,1.);color=vec4(rgb*pixel.a,pixel.a);}";

static int upload_frame(OHAbility_VideoNativeFrame *f, uint32_t texture,
                        const OHAbility_VideoGLUploadOptions *options) {
    if (!f || !texture)
        return OH_ABILITY_ERROR_INVALID_ARG;
    OHAbility_VideoGLFrame *view = NULL;
    int rc = OHAbility_VideoNativeFrameImportGL(f, &view);
    if (rc)
        return rc;
    OHAbility_VideoGLFrameInfo info;
    OHAbility_VideoGLFrameGetInfo(view, &info);

    GLint program, vao, draw, read, viewport[4], active, external, sampler;
    GLint mask[4];
    const GLenum caps[] = {GL_BLEND,
                           GL_SCISSOR_TEST,
                           GL_DEPTH_TEST,
                           GL_STENCIL_TEST,
                           GL_CULL_FACE,
                           GL_RASTERIZER_DISCARD,
                           GL_SAMPLE_ALPHA_TO_COVERAGE,
                           GL_SAMPLE_COVERAGE,
                           GL_DITHER};
    GLboolean enabled[sizeof(caps) / sizeof(caps[0])];
    glGetIntegerv(GL_CURRENT_PROGRAM, &program);
    glGetIntegerv(GL_VERTEX_ARRAY_BINDING, &vao);
    glGetIntegerv(GL_DRAW_FRAMEBUFFER_BINDING, &draw);
    glGetIntegerv(GL_READ_FRAMEBUFFER_BINDING, &read);
    glGetIntegerv(GL_VIEWPORT, viewport);
    glGetIntegerv(GL_ACTIVE_TEXTURE, &active);
    // Use integer components: some emulator drivers mishandle boolean arrays.
    glGetIntegerv(GL_COLOR_WRITEMASK, mask);
    glActiveTexture(GL_TEXTURE0);
    glGetIntegerv(GL_TEXTURE_BINDING_EXTERNAL_OES, &external);
    glGetIntegerv(GL_SAMPLER_BINDING, &sampler);
    for (size_t i = 0; i < sizeof(caps) / sizeof(caps[0]); ++i) {
        enabled[i] = glIsEnabled(caps[i]);
        glDisable(caps[i]);
    }
    glColorMask(GL_TRUE, GL_TRUE, GL_TRUE, GL_TRUE);
    glBindSampler(0, 0);
    GLuint vs = shader(GL_VERTEX_SHADER, vertex), fs = shader(GL_FRAGMENT_SHADER, fragment),
           pipeline = 0, fbo = 0, quad = 0;
    rc = OH_ABILITY_ERROR_UNSUPPORTED;
    if (!vs || !fs)
        goto cleanup;
    pipeline = glCreateProgram();
    glAttachShader(pipeline, vs);
    glAttachShader(pipeline, fs);
    glLinkProgram(pipeline);
    GLint linked = 0;
    glGetProgramiv(pipeline, GL_LINK_STATUS, &linked);
    if (!linked)
        goto cleanup;
    glBindTexture(GL_TEXTURE_EXTERNAL_OES, info.texture);
    glGenFramebuffers(1, &fbo);
    glBindFramebuffer(GL_FRAMEBUFFER, fbo);
    glFramebufferTexture2D(GL_FRAMEBUFFER, GL_COLOR_ATTACHMENT0, GL_TEXTURE_2D, texture, 0);
    if (glCheckFramebufferStatus(GL_FRAMEBUFFER) != GL_FRAMEBUFFER_COMPLETE)
        goto cleanup;
    if (options->output == OH_ABILITY_VIDEO_GL_EXTENDED_SRGB) {
        GLint type = 0;
        glGetFramebufferAttachmentParameteriv(GL_FRAMEBUFFER, GL_COLOR_ATTACHMENT0,
                                              GL_FRAMEBUFFER_ATTACHMENT_COMPONENT_TYPE, &type);
        if (type != GL_FLOAT)
            goto cleanup;
        const GLenum sizes[] = {
            GL_FRAMEBUFFER_ATTACHMENT_RED_SIZE, GL_FRAMEBUFFER_ATTACHMENT_GREEN_SIZE,
            GL_FRAMEBUFFER_ATTACHMENT_BLUE_SIZE, GL_FRAMEBUFFER_ATTACHMENT_ALPHA_SIZE};
        for (size_t i = 0; i < sizeof(sizes) / sizeof(sizes[0]); ++i) {
            GLint bits = 0;
            glGetFramebufferAttachmentParameteriv(GL_FRAMEBUFFER, GL_COLOR_ATTACHMENT0, sizes[i],
                                                  &bits);
            if (bits < 16)
                goto cleanup;
        }
    }
    glGenVertexArrays(1, &quad);
    glBindVertexArray(quad);
    glUseProgram(pipeline);
    glViewport(0, 0, info.width, info.height);
    glUniform1i(glGetUniformLocation(pipeline, "source"), 0);
    glUniform1i(glGetUniformLocation(pipeline, "rotation"), info.rotation);
    glUniform1i(glGetUniformLocation(pipeline, "flips"), info.flip);
    glUniform1i(glGetUniformLocation(pipeline, "transfer"), info.transfer);
    glUniform1i(glGetUniformLocation(pipeline, "gamut"), info.gamut);
    glUniform1i(glGetUniformLocation(pipeline, "outputMode"), options->output);
    glUniform1f(glGetUniformLocation(pipeline, "referenceWhite"), options->reference_white_nits);
    glUniform1f(glGetUniformLocation(pipeline, "hlgPeak"), options->hlg_peak_nits);
    glUniform2f(glGetUniformLocation(pipeline, "crop"), info.crop_x, info.crop_y);
    glUniform2f(glGetUniformLocation(pipeline, "codedRange"), info.range_offset, info.range_scale);
    glDrawArrays(GL_TRIANGLES, 0, 3);
    rc = glGetError() == GL_NO_ERROR ? 0 : OH_ABILITY_ERROR_BRIDGE;
cleanup:
    glUseProgram(program);
    glBindVertexArray(vao);
    glBindFramebuffer(GL_DRAW_FRAMEBUFFER, draw);
    glBindFramebuffer(GL_READ_FRAMEBUFFER, read);
    glViewport(viewport[0], viewport[1], viewport[2], viewport[3]);
    glColorMask(mask[0], mask[1], mask[2], mask[3]);
    for (size_t i = 0; i < sizeof(caps) / sizeof(caps[0]); ++i)
        if (enabled[i])
            glEnable(caps[i]);
    glBindTexture(GL_TEXTURE_EXTERNAL_OES, external);
    glBindSampler(0, sampler);
    glActiveTexture(active);
    if (quad)
        glDeleteVertexArrays(1, &quad);
    if (fbo)
        glDeleteFramebuffers(1, &fbo);
    if (pipeline)
        glDeleteProgram(pipeline);
    if (vs)
        glDeleteShader(vs);
    if (fs)
        glDeleteShader(fs);
    int release_rc = OHAbility_VideoGLFrameRelease(view);
    if (release_rc)
        rc = release_rc;
    // CPU fallback must not inherit GL errors produced by a failed import.
    // Valid caller GL state is required on entry; consume only this operation's
    // error results, including cleanup failures.
    for (int i = 0; i < 16 && glGetError() != GL_NO_ERROR; ++i)
        rc = OH_ABILITY_ERROR_BRIDGE;
    return rc;
}

int OHAbility_VideoNativeFrameUploadGL(OHAbility_VideoNativeFrame *f, uint32_t texture) {
    const OHAbility_VideoGLUploadOptions options = {OH_ABILITY_VIDEO_GL_SDR, 203, 1000};
    return upload_frame(f, texture, &options);
}

int OHAbility_VideoNativeFrameUploadGLWithOptions(OHAbility_VideoNativeFrame *f, uint32_t texture,
                                                  const OHAbility_VideoGLUploadOptions *options) {
    if (!options ||
        (options->output != OH_ABILITY_VIDEO_GL_SDR &&
         options->output != OH_ABILITY_VIDEO_GL_EXTENDED_SRGB) ||
        !isfinite(options->reference_white_nits) || options->reference_white_nits < 1 ||
        options->reference_white_nits > 10000 || !isfinite(options->hlg_peak_nits) ||
        options->hlg_peak_nits < 400 || options->hlg_peak_nits > 10000)
        return OH_ABILITY_ERROR_INVALID_ARG;
    return upload_frame(f, texture, options);
}
