/* Decoder buffers are imported as external textures. A GPU pass normalizes
 * crop/transform/colour into the caller's RGBA8 texture. No CPU map/read/upload.
 * Resources are scoped to this call, so context loss never leaves cached names. */
#include "video_internal.h"
#include <EGL/egl.h>
#include <EGL/eglext.h>
#include <GLES3/gl3.h>

#include <GLES2/gl2ext.h>
#include <native_buffer/native_buffer.h>
#include <string.h>

static bool external_supported(void) {
    GLint count = 0;
    glGetIntegerv(GL_NUM_EXTENSIONS, &count);
    for (GLint i = 0; i < count; ++i) {
        const char *name = (const char *)glGetStringi(GL_EXTENSIONS, (GLuint)i);
        if (name && !strcmp(name, "GL_OES_EGL_image_external_essl3"))
            return true;
    }
    return false;
}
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
    "precision highp float; uniform samplerExternalOES source; in vec2 coord; out vec4 color;"
    "uniform int rotation, flips, transfer, gamut; uniform vec2 crop, codedRange;"
    "vec3 linearize(vec3 x){x=clamp(x,0.,1.);"
    "if(transfer==1){vec3 p=pow(x,vec3(1./78.84375));return "
    "10000.*pow(max(p-.8359375,0.)/(18.8515625-18.6875*p),vec3(1./.1593017578125));}"
    "if(transfer==2)return "
    "mix((exp((x-.55991073)/.17883277)+.28466892)/12.,x*x/3.,lessThanEqual(x,vec3(.5)));"
    "if(transfer==4)return x;return "
    "mix(pow((x+.055)/1.055,vec3(2.4)),x/12.92,lessThanEqual(x,vec3(.04045)));}"
    "void main(){vec2 uv=coord; if(rotation==1)uv=vec2(coord.y,1.-coord.x);"
    "else if(rotation==2)uv=1.-coord;else if(rotation==3)uv=vec2(1.-coord.y,coord.x);"
    "if(flips==1)uv.x=1.-uv.x;else if(flips==2)uv.y=1.-uv.y;"
    "vec4 pixel=texture(source,uv*crop); vec3 rgb=pixel.rgb;"
    "if(transfer!=0){rgb=linearize((rgb-codedRange.x)*codedRange.y);"
    "if(transfer==2){float "
    "y=dot(rgb,gamut==2?vec3(.22897456,.69173852,.07928691):vec3(.2627,.678,.0593));rgb*=1000.*pow("
    "max(y,0.),.2);}"
    "if(gamut==2)rgb=mat3(1.22494018,-.04205695,-.01963755,-.22494018,1.04205695,-.07863605,0.,0.,"
    "1.09827360)*rgb;"
    "else "
    "if(gamut==1)rgb=mat3(1.660491,-.124550,-.018151,-.587641,1.132900,-.100579,-.072850,-.008349,"
    "1.118730)*rgb;"
    "if(transfer==1||transfer==2){float y=max(dot(rgb,vec3(.2126,.7152,.0722)),0.)/203.;float "
    "w=1000./203.;rgb*=(1.+y/(w*w))/((1.+y)*203.);}"
    "rgb=clamp(rgb,0.,1.);rgb=mix(1.055*pow(rgb,vec3(1./"
    "2.4))-.055,12.92*rgb,lessThanEqual(rgb,vec3(.0031308)));}"
    "color=vec4(clamp(rgb,0.,1.)*pixel.a,pixel.a);}";

static int upload_frame(OHAbility_VideoNativeFrame *f, uint32_t texture) {
    if (!f || !texture)
        return OH_ABILITY_ERROR_INVALID_ARG;
    EGLDisplay display = eglGetCurrentDisplay();
    if (display == EGL_NO_DISPLAY || eglGetCurrentContext() == EGL_NO_CONTEXT)
        return OH_ABILITY_ERROR_NOT_READY;
    PFNEGLCREATEIMAGEKHRPROC create =
        (PFNEGLCREATEIMAGEKHRPROC)eglGetProcAddress("eglCreateImageKHR");
    PFNEGLDESTROYIMAGEKHRPROC destroy =
        (PFNEGLDESTROYIMAGEKHRPROC)eglGetProcAddress("eglDestroyImageKHR");
    PFNGLEGLIMAGETARGETTEXTURE2DOESPROC bind =
        (PFNGLEGLIMAGETARGETTEXTURE2DOESPROC)eglGetProcAddress("glEGLImageTargetTexture2DOES");
    if (!create || !destroy || !bind || !external_supported())
        return OH_ABILITY_ERROR_UNSUPPORTED;
    int matrix, transfer;
    int rc = oh_video_native_color(f, &matrix, &transfer);
    if (rc)
        return rc;
    OH_NativeBuffer *buffer = NULL;
    rc = OH_NativeBuffer_FromNativeWindowBuffer(f->window_buffer, &buffer);
    if (rc)
        return rc;
    OH_NativeBuffer_Config config;
    OH_NativeBuffer_GetConfig(buffer, &config);
    if (config.width < f->width || config.height < f->height)
        return OH_ABILITY_ERROR_UNSUPPORTED;
    EGLint attrs[] = {EGL_IMAGE_PRESERVED_KHR, EGL_TRUE, EGL_NONE};
    EGLImageKHR image = create(display, EGL_NO_CONTEXT, EGL_NATIVE_BUFFER_OHOS,
                               (EGLClientBuffer)f->window_buffer, attrs);
    if (image == EGL_NO_IMAGE_KHR)
        return OH_ABILITY_ERROR_UNSUPPORTED;

    GLint program, vao, draw, read, viewport[4], active, external, sampler;
    GLboolean mask[4];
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
    glGetBooleanv(GL_COLOR_WRITEMASK, mask);
    glActiveTexture(GL_TEXTURE0);
    glGetIntegerv(GL_TEXTURE_BINDING_EXTERNAL_OES, &external);
    glGetIntegeri_v(GL_SAMPLER_BINDING, 0, &sampler);
    for (size_t i = 0; i < sizeof(caps) / sizeof(caps[0]); ++i) {
        enabled[i] = glIsEnabled(caps[i]);
        glDisable(caps[i]);
    }
    glColorMask(GL_TRUE, GL_TRUE, GL_TRUE, GL_TRUE);
    glBindSampler(0, 0);
    GLuint vs = shader(GL_VERTEX_SHADER, vertex), fs = shader(GL_FRAGMENT_SHADER, fragment),
           pipeline = 0, tex = 0, fbo = 0, quad = 0;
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
    glGenTextures(1, &tex);
    glBindTexture(GL_TEXTURE_EXTERNAL_OES, tex);
    glTexParameteri(GL_TEXTURE_EXTERNAL_OES, GL_TEXTURE_MIN_FILTER, GL_LINEAR);
    glTexParameteri(GL_TEXTURE_EXTERNAL_OES, GL_TEXTURE_MAG_FILTER, GL_LINEAR);
    glTexParameteri(GL_TEXTURE_EXTERNAL_OES, GL_TEXTURE_WRAP_S, GL_CLAMP_TO_EDGE);
    glTexParameteri(GL_TEXTURE_EXTERNAL_OES, GL_TEXTURE_WRAP_T, GL_CLAMP_TO_EDGE);
    bind(GL_TEXTURE_EXTERNAL_OES, image);
    glGenFramebuffers(1, &fbo);
    glBindFramebuffer(GL_FRAMEBUFFER, fbo);
    glFramebufferTexture2D(GL_FRAMEBUFFER, GL_COLOR_ATTACHMENT0, GL_TEXTURE_2D, texture, 0);
    if (glCheckFramebufferStatus(GL_FRAMEBUFFER) != GL_FRAMEBUFFER_COMPLETE)
        goto cleanup;
    glGenVertexArrays(1, &quad);
    glBindVertexArray(quad);
    glUseProgram(pipeline);
    int rotation = f->transform < 4   ? f->transform
                   : f->transform < 6 ? 0
                                      : 1 + (f->transform - 6) / 2;
    int32_t width, height;
    OHAbility_VideoNativeFrameSize(f, &width, &height);
    glViewport(0, 0, width, height);
    glUniform1i(glGetUniformLocation(pipeline, "source"), 0);
    glUniform1i(glGetUniformLocation(pipeline, "rotation"), rotation);
    glUniform1i(glGetUniformLocation(pipeline, "flips"), f->transform < 4   ? 0
                                                         : f->transform & 1 ? 2
                                                                            : 1);
    glUniform1i(glGetUniformLocation(pipeline, "transfer"), transfer);
    glUniform1i(glGetUniformLocation(pipeline, "gamut"), matrix >= 6 ? 2 : matrix >= 4 ? 1 : 0);
    glUniform2f(glGetUniformLocation(pipeline, "crop"), (float)f->width / config.width,
                (float)f->height / config.height);
    bool rgb = config.format == NATIVEBUFFER_PIXEL_FMT_RGBA_8888 ||
               config.format == NATIVEBUFFER_PIXEL_FMT_RGBX_8888 ||
               config.format == NATIVEBUFFER_PIXEL_FMT_BGRA_8888 ||
               config.format == NATIVEBUFFER_PIXEL_FMT_RGBA_1010102;
    bool limited = matrix == 0 || matrix == 1 || matrix == 4 || matrix == 6;
    bool ten = config.format == NATIVEBUFFER_PIXEL_FMT_RGBA_1010102;
    glUniform2f(glGetUniformLocation(pipeline, "codedRange"),
                rgb && limited ? ten ? 64.0f / 1023 : 16.0f / 255 : 0,
                rgb && limited ? ten ? 1023.0f / 876 : 255.0f / 219 : 1);
    glDrawArrays(GL_TRIANGLES, 0, 3);
    // Complete all reads before the imported image/producer lease can go away.
    glFinish();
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
    if (tex)
        glDeleteTextures(1, &tex);
    if (pipeline)
        glDeleteProgram(pipeline);
    if (vs)
        glDeleteShader(vs);
    if (fs)
        glDeleteShader(fs);
    destroy(display, image);
    // CPU fallback must not inherit GL errors produced by a failed import.
    // Valid caller GL state is required on entry; consume only this operation's
    // error results, including cleanup failures.
    for (int i = 0; i < 16 && glGetError() != GL_NO_ERROR; ++i)
        rc = OH_ABILITY_ERROR_BRIDGE;
    return rc;
}

int OHAbility_VideoNativeFrameUploadGL(OHAbility_VideoNativeFrame *f, uint32_t texture) {
    if (!f)
        return OH_ABILITY_ERROR_INVALID_ARG;
    pthread_mutex_lock(&f->access_lock);
    int rc = upload_frame(f, texture);
    pthread_mutex_unlock(&f->access_lock);
    return rc;
}
