#!/usr/bin/env python3
# SPDX-License-Identifier: MIT OR Apache-2.0
"""Exercise the real video shader math on host GLES (not OHOS buffer import).

Pass --libraries pointing at an ANGLE directory with libEGL/libGLESv2.dylib.
The host uses a 2D sampler because it has no OHOS decoder-buffer allocator.
"""
import argparse
import ast
import ctypes as c
from pathlib import Path
import re
import math
import os
import subprocess
import tempfile

parser = argparse.ArgumentParser()
parser.add_argument('--libraries', type=Path, required=True)
parser.add_argument('--sdk-native', type=Path, help='also run the C upload against ANGLE using a test-only 2D importer')
args = parser.parse_args()
gl = c.CDLL(str(args.libraries / 'libGLESv2.dylib'), mode=c.RTLD_GLOBAL)
egl = c.CDLL(str(args.libraries / 'libEGL.dylib'), mode=c.RTLD_GLOBAL)

def fn(lib, name, result, *params):
    f = getattr(lib, name); f.restype = result; f.argtypes = params
    return f

I, U, F, P = c.c_int, c.c_uint, c.c_float, c.c_void_p
getproc = fn(egl, 'eglGetProcAddress', P, c.c_char_p)
platform = c.CFUNCTYPE(P, U, P, c.POINTER(I))(getproc(b'eglGetPlatformDisplayEXT'))
display = platform(0x3202, None, (I * 3)(0x3203, 0x3489, 0x3038))
major, minor = I(), I()
assert fn(egl, 'eglInitialize', U, P, c.POINTER(I), c.POINTER(I))(display, c.byref(major), c.byref(minor))
assert fn(egl, 'eglBindAPI', U, U)(0x30A0)
config, count = P(), I()
attrs = (I * 13)(0x3033, 1, 0x3040, 0x40, 0x3024, 8, 0x3023, 8, 0x3022, 8, 0x3021, 8, 0x3038)
assert fn(egl, 'eglChooseConfig', U, P, c.POINTER(I), c.POINTER(P), I, c.POINTER(I))(display, attrs, c.byref(config), 1, c.byref(count)) and count.value
surface = fn(egl, 'eglCreatePbufferSurface', P, P, P, c.POINTER(I))(display, config, (I * 5)(0x3057, 2, 0x3056, 2, 0x3038))
context = fn(egl, 'eglCreateContext', P, P, P, P, c.POINTER(I))(display, config, None, (I * 3)(0x3098, 3, 0x3038))
assert context and surface
assert fn(egl, 'eglMakeCurrent', U, P, P, P, P)(display, surface, surface, context)
get_string = fn(gl, 'glGetString', c.c_char_p, U)
print('host GLES:', get_string(0x1F02).decode(), get_string(0x1F01).decode())
source = (Path(__file__).resolve().parents[1] / 'ability/src/video_gl.c').read_text()

def text(name):
    block = re.search(r'static const char \*' + name + r'\s*=\s*(.*?);\n', source, re.S).group(1)
    return ''.join(ast.literal_eval(s) for s in re.findall(r'"(?:[^"\\]|\\.)*"', block))

def shader(kind, src):
    shader = fn(gl, 'glCreateShader', U, U)(kind)
    encoded = c.c_char_p(src.encode())
    fn(gl, 'glShaderSource', None, U, I, c.POINTER(c.c_char_p), P)(shader, 1, c.byref(encoded), None)
    fn(gl, 'glCompileShader', None, U)(shader)
    success = I(); fn(gl, 'glGetShaderiv', None, U, U, c.POINTER(I))(shader, 0x8B81, c.byref(success))
    if not success.value:
        log = c.create_string_buffer(8192)
        fn(gl, 'glGetShaderInfoLog', None, U, I, P, P)(shader, len(log), None, log)
        raise AssertionError(log.value.decode())
    return shader

vertex = shader(0x8B31, text('vertex'))
fragment = shader(0x8B30, text('fragment').replace('#extension GL_OES_EGL_image_external_essl3 : require\n', '').replace('samplerExternalOES', 'sampler2D'))
program = fn(gl, 'glCreateProgram', U)()
attach = fn(gl, 'glAttachShader', None, U, U)
attach(program, vertex); attach(program, fragment)
fn(gl, 'glLinkProgram', None, U)(program)
linked = I(); fn(gl, 'glGetProgramiv', None, U, U, c.POINTER(I))(program, 0x8B82, c.byref(linked)); assert linked.value
fn(gl, 'glUseProgram', None, U)(program)
get_uniform = fn(gl, 'glGetUniformLocation', I, U, c.c_char_p)
uniform1 = fn(gl, 'glUniform1i', None, I, I)
uniformf = fn(gl, 'glUniform1f', None, I, F)
uniform2 = fn(gl, 'glUniform2f', None, I, F, F)
def u(name, value): uniform1(get_uniform(program, name.encode()), value)
def uf(name, value): uniformf(get_uniform(program, name.encode()), value)
u('source', 0); u('gamut', 1)
uf('referenceWhite', 203); uf('hlgPeak', 1000)
uniform2(get_uniform(program, b'crop'), 1, 1)
uniform2(get_uniform(program, b'codedRange'), 0, 1)
texture, vao = U(), U()
fn(gl, 'glGenTextures', None, I, c.POINTER(U))(1, c.byref(texture))
fn(gl, 'glBindTexture', None, U, U)(0x0DE1, texture)
param = fn(gl, 'glTexParameteri', None, U, U, I)
for key in [0x2800, 0x2801]: param(0x0DE1, key, 0x2600)
for key in [0x2802, 0x2803]: param(0x0DE1, key, 0x812F)
fn(gl, 'glGenVertexArrays', None, I, c.POINTER(U))(1, c.byref(vao))
fn(gl, 'glBindVertexArray', None, U)(vao)
fn(gl, 'glViewport', None, I, I, I, I)(0, 0, 2, 2)
fn(gl, 'glDisable', None, U)(0x0BD0)  # deterministic quantization, no dithering
upload = fn(gl, 'glTexImage2D', None, U, I, I, I, I, I, U, U, P)
draw = fn(gl, 'glDrawArrays', None, U, I, I)
read = fn(gl, 'glReadPixels', None, I, I, I, I, U, U, P)
error = fn(gl, 'glGetError', U)
def render(pixels):
    upload(0x0DE1, 0, 0x8814, 2, 2, 0, 0x1908, 0x1406, (F * 16)(*pixels))
    draw(4, 0, 3)
    out = (c.c_ubyte * 16)(); read(0, 0, 2, 2, 0x1908, 0x1401, out)
    assert error() == 0
    return list(out)
# Rotation/flips use four distinct source quadrants, including alpha.
pixels = [1,0,0,1, 0,1,0,1, 0,0,1,1, 1,1,1,.5]
for transform in range(12):
    rotation = transform if transform < 4 else 0 if transform < 6 else 1+(transform-6)//2
    flips = 0 if transform < 4 else 2 if transform & 1 else 1
    u('rotation', rotation); u('flips', flips); u('transfer', 0)
    out = render(pixels)
    expected = [0] * 16
    for y in range(2):
        for x in range(2):
            xx, yy = (1-x if flips == 1 else x), (1-y if flips == 2 else y)
            ox, oy = [(xx,yy), (1-yy,xx), (1-xx,1-yy), (yy,1-xx)][rotation]
            p = pixels[4*(y*2+x):4*(y*2+x)+4]
            expected[4*(oy*2+ox):4*(oy*2+ox)+4] = [round(v*p[3]*255) for v in p[:3]] + [round(p[3]*255)]
    assert max(abs(a-b) for a,b in zip(out,expected)) <= 1, (transform,out,expected)
u('rotation', 0); u('flips', 0)
# SDR limited-range RGB must normalize even when no transfer conversion runs.
u('transfer', 0)
uniform2(get_uniform(program, b'codedRange'), 16/255, 255/219)
limited = render([v for code in [16/255, 125.5/255, 235/255, 1] for v in [code,code,code,1]])
assert limited[:4] == [0,0,0,255] and all(127 <= v <= 128 for v in limited[4:7]) and limited[8:] == [255]*8, limited
uniform2(get_uniform(program, b'codedRange'), 0, 1)
u('transfer', 1)
pq = render([v for code in [0, .5080784, .7518271, 1] for v in [code,code,code,1]])
assert pq[0] == 0 and 153 <= pq[4] <= 164 and pq[8] >= 253 and pq[12] == 255, pq
u('transfer', 2)
hlg = render([.75,.75,.75,1]*4)
assert 186 <= hlg[0] <= 196 and max(hlg[:3])-min(hlg[:3]) <= 1, hlg

# A real half-float render target must retain HDR highlights and negative gamut
# components. Compare the GLSL against independent double-precision equations.
bind_tex = fn(gl, 'glBindTexture', None, U, U)
gen_tex = fn(gl, 'glGenTextures', None, I, c.POINTER(U))
bind_fb = fn(gl, 'glBindFramebuffer', None, U, U)
attach_tex = fn(gl, 'glFramebufferTexture2D', None, U, U, U, U, I)
float_texture, framebuffer = U(), U()
gen_tex(1, c.byref(float_texture)); bind_tex(0x0DE1, float_texture)
upload(0x0DE1, 0, 0x881A, 2, 2, 0, 0x1908, 0x140B, None)  # RGBA16F
fn(gl, 'glGenFramebuffers', None, I, c.POINTER(U))(1, c.byref(framebuffer))
bind_fb(0x8D40, framebuffer); attach_tex(0x8D40, 0x8CE0, 0x0DE1, float_texture, 0)
assert fn(gl, 'glCheckFramebufferStatus', U, U)(0x8D40) == 0x8CD5
bind_tex(0x0DE1, texture)
u('outputMode', 1)

def encode(x):
    a = abs(x)
    return math.copysign(12.92*a if a <= .0031308 else 1.055*a**(1/2.4)-.055, x)

def expected(pixel, transfer, gamut, white=203, peak=1000):
    rgb, alpha = pixel[:3], pixel[3]
    if transfer == 0:
        return [x*alpha for x in rgb] + [alpha]
    def linear(x):
        if transfer == 1:
            x = min(max(x, 0), 1)
            p = x ** (32/2523)
            return 10000 * (max(p-3424/4096, 0)/(2413/128-2392/128*p)) ** (16384/2610)
        if transfer == 2:
            a = abs(x)
            return math.copysign(a*a/3 if a <= .5 else (math.exp((a-.55991073)/.17883277)+.28466892)/12, x)
        if transfer == 4:
            return x
        return math.copysign(abs(x)/12.92 if abs(x) <= .04045 else ((abs(x)+.055)/1.055)**2.4, x)
    rgb = [linear(x) for x in rgb]
    if transfer == 2:
        luma = [[.2126,.7152,.0722], [.2627,.678,.0593], [.22897456,.69173852,.07928691]][gamut]
        y = sum(a*b for a,b in zip(rgb,luma))
        gamma = 1.2*1.111**math.log2(peak/1000) if peak > 2000 else 1.2+.42*math.log10(peak/1000)
        scale = peak * max(y,0)**(gamma-1)
        rgb = [x*scale for x in rgb]
    matrices = [None,
        [[1.660491,-.587641,-.072850],[-.124550,1.132900,-.008349],[-.018151,-.100579,1.118730]],
        [[1.22494018,-.22494018,0],[-.04205695,1.04205695,0],[-.01963755,-.07863605,1.09827360]]]
    if gamut:
        rgb = [sum(a*b for a,b in zip(row,rgb)) for row in matrices[gamut]]
    if transfer in (1, 2):
        rgb = [x/white for x in rgb]
    return [encode(x)*alpha for x in rgb] + [alpha]

def read_float():
    out = (F * 16)(); read(0, 0, 2, 2, 0x1908, 0x1406, out)
    assert error() == 0
    return list(out)

def check_float(actual, reference):
    assert all(math.isfinite(a) and abs(a-b) <= max(.003, abs(b)*.002)
               for a,b in zip(actual,reference)), (actual,reference)

cases = 0
for transfer in range(5):
    for gamut in range(3):
        for white, peak in [(203,1000), (80,400), (203,4000), (1,10000), (10000,2000)]:
            u('transfer', transfer); u('gamut', gamut)
            uf('referenceWhite', white); uf('hlgPeak', peak)
            pixels = [[.7518271,.7518271,.7518271,1], [1,0,0,.5], [-.05,1.05,0,1], [1,1,1,0]]
            upload(0x0DE1, 0, 0x8814, 2, 2, 0, 0x1908, 0x1406, (F * 16)(*[v for p in pixels for v in p]))
            draw(4, 0, 3)
            check_float(read_float(), [v for p in pixels for v in expected(p,transfer,gamut,white,peak)])
            cases += 1

# C execution covers destination validation, cleanup and state restoration;
# only the unavailable external OES import/sampler is replaced in a temp copy.
if args.sdk_native:
    root = Path(__file__).resolve().parents[1]
    with tempfile.TemporaryDirectory(prefix='ability-video-gl-') as temp:
        temp = Path(temp)
        standin = source.replace('GL_TEXTURE_BINDING_EXTERNAL_OES', 'GL_TEXTURE_BINDING_2D').replace(
            'GL_TEXTURE_EXTERNAL_OES', 'GL_TEXTURE_2D').replace(
            r'#extension GL_OES_EGL_image_external_essl3 : require\n', '').replace('samplerExternalOES', 'sampler2D')
        (temp / 'video_gl.c').write_text(standin)
        library = temp / 'video_gl.dylib'
        subprocess.run([os.environ.get('CC','clang'), '-std=c11', '-Wall', '-Wextra', '-Werror',
            '-dynamiclib', '-I', str(root/'ability/include'), '-I', str(root/'ability/src'),
            '-idirafter', str(args.sdk_native/'sysroot/usr/include'), str(temp/'video_gl.c'),
            str(root/'tests/video_gl_host.c'), str(args.libraries/'libEGL.dylib'),
            str(args.libraries/'libGLESv2.dylib'), '-Wl,-rpath,'+str(args.libraries), '-o', str(library)], check=True)
        native = c.CDLL(str(library))
        class Options(c.Structure):
            _fields_ = [('output',I), ('white',F), ('peak',F)]
        class Info(c.Structure):
            _fields_ = [('texture',U),('target',U),('width',I),('height',I),('rotation',I),('flip',I),
                ('transfer',I),('gamut',I),('crop_x',F),('crop_y',F),('offset',F),('scale',F)]
        set_info = fn(native,'test_video_frame',None,c.POINTER(Info))
        live = fn(native,'test_video_live',I)
        copy = fn(native,'OHAbility_VideoNativeFrameUploadGLWithOptions',I,P,U,c.POINTER(Options))
        get_i = fn(gl,'glGetIntegerv',None,U,c.POINTER(I))
        active_texture = fn(gl,'glActiveTexture',None,U)
        def state():
            values = []
            for key, size in [(0x8B8D,1),(0x85B5,1),(0x8CA6,1),(0x8CAA,1),(0x0BA2,4),(0x84E0,1),(0x8919,1),(0x8069,1)]:
                value = (I*size)(); get_i(key,value); values.extend(value)
            active = I(); get_i(0x84E0,c.byref(active))
            active_texture(0x84C0)
            for key in [0x8919,0x8069]:
                value = I(); get_i(key,c.byref(value)); values.append(value.value)
            active_texture(active.value)
            return values
        options = Options(1,203,1000)
        info = Info(texture.value,0x0DE1,2,2,0,0,1,1,1,1,0,1)
        set_info(c.byref(info))
        before = state()
        for invalid in [Options(7,203,1000), Options(1,0,1000), Options(1,float('nan'),1000),
                        Options(1,203,float('inf')), Options(1,203,399), Options(1,203,10001)]:
            assert copy(P(1),float_texture,c.byref(invalid)) != 0 and live() == 0
        assert copy(None,float_texture,c.byref(options)) != 0
        assert copy(P(1),0,c.byref(options)) != 0
        assert copy(P(1),float_texture,None) != 0
        assert state() == before
        # Non-floating destination must be rejected, rather than clamping HDR.
        byte_texture = U(); gen_tex(1,c.byref(byte_texture)); bind_tex(0x0DE1,byte_texture)
        upload(0x0DE1,0,0x8058,2,2,0,0x1908,0x1401,None)
        bind_tex(0x0DE1,texture)
        before = state()
        assert copy(P(1),byte_texture,c.byref(options)) != 0 and live() == 0
        assert state() == before and error() == 0
        caps = [0x0BE2,0x0C11,0x0B71,0x0B90,0x0B44,0x8C89,0x809E,0x80A0,0x0BD0]
        enable = fn(gl,'glEnable',None,U); disable = fn(gl,'glDisable',None,U)
        is_enabled = fn(gl,'glIsEnabled',c.c_ubyte,U)
        mask = fn(gl,'glColorMask',None,c.c_ubyte,c.c_ubyte,c.c_ubyte,c.c_ubyte)
        for cap in caps: enable(cap)
        mask(0,1,0,1)
        sampler = U()
        fn(gl,'glGenSamplers',None,I,c.POINTER(U))(1,c.byref(sampler))
        fn(gl,'glBindSampler',None,U,U)(0,sampler)
        active_texture(0x84C0+3)
        bind_tex(0x0DE1,byte_texture)
        bind_fb(0x8CA8,0)  # different read/draw framebuffer bindings
        fn(gl,'glViewport',None,I,I,I,I)(3,4,7,8)
        for transfer in range(5):
            for gamut in range(3):
                info.transfer, info.gamut = transfer,gamut
                set_info(c.byref(info))
                before = state()
                assert copy(P(1),float_texture,c.byref(options)) == 0 and live() == 0
                assert state() == before and all(is_enabled(cap) for cap in caps)
                values = (c.c_ubyte*4)()
                fn(gl,'glGetBooleanv',None,U,P)(0x0C23,values)
                assert list(values) == [0,1,0,1]
                bind_fb(0x8CA8,framebuffer)
                check_float(read_float(), [v for p in pixels for v in expected(p,transfer,gamut)])
                bind_fb(0x8CA8,0)
                cases += 1
        for cap in caps: disable(cap)
        mask(1,1,1,1)
        assert fn(egl,'eglMakeCurrent',U,P,P,P,P)(display,None,None,None)
        assert copy(P(1),float_texture,c.byref(options)) != 0 and live() == 0
        assert fn(egl,'eglMakeCurrent',U,P,P,P,P)(display,surface,surface,context)
        print('C upload: half-float output, invalid/8-bit rejection, missing context, GL state and lease cleanup passed (2D stand-in)')
print('extended video:', cases, 'floating-point cases passed; negative gamut components, HDR highlights, alpha and HLG peaks retained')
fn(egl, 'eglMakeCurrent', U, P, P, P, P)(display, None, None, None)
fn(egl, 'eglDestroyContext', U, P, P)(display, context)
fn(egl, 'eglDestroySurface', U, P, P)(display, surface)
fn(egl, 'eglTerminate', U, P)(display)
print('PASS: 12 transforms, premultiplied alpha, SDR limited range, PQ and HLG SDR conversion; OHOS EGLImage import remains a device check')
