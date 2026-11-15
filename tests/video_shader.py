#!/usr/bin/env python3
"""Exercise the real video shader math on host GLES (not OHOS buffer import).

Pass --libraries pointing at an ANGLE directory with libEGL/libGLESv2.dylib.
The host uses a 2D sampler because it has no OHOS decoder-buffer allocator.
"""
import argparse
import ast
import ctypes as c
from pathlib import Path
import re

parser = argparse.ArgumentParser()
parser.add_argument('--libraries', type=Path, required=True)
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
uniform2 = fn(gl, 'glUniform2f', None, I, F, F)
def u(name, value): uniform1(get_uniform(program, name.encode()), value)
u('source', 0); u('gamut', 1)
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
fn(egl, 'eglMakeCurrent', U, P, P, P, P)(display, None, None, None)
fn(egl, 'eglDestroyContext', U, P, P)(display, context)
fn(egl, 'eglDestroySurface', U, P, P)(display, surface)
fn(egl, 'eglTerminate', U, P)(display)
print('PASS: 12 transforms, premultiplied alpha, SDR limited range, PQ and HLG SDR conversion; OHOS EGLImage import remains a device check')
