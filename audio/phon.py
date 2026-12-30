"""Retrieve Turkish speech units for the singing synthesizer."""

import ctypes as C

import espeakng_loader as es
import numpy as np

lib = C.CDLL(es.get_library_path())


class Event(C.Structure):
    _fields_ = [
        ("type", C.c_int),
        ("id", C.c_uint),
        ("pos", C.c_int),
        ("length", C.c_int),
        ("msec", C.c_int),
        ("sample", C.c_int),
        ("data", C.c_void_p),
        ("ph", C.c_char * 8),
    ]


rate = lib.espeak_Initialize(2, 0, str(es.get_data_path()).encode(), 1)
if rate <= 0 or lib.espeak_SetVoiceByName(b"tr") != 0:
    raise RuntimeError("eSpeak NG could not initialise the Turkish voice")
cb = C.CFUNCTYPE(C.c_int, C.POINTER(C.c_short), C.c_int, C.POINTER(Event))
audio = []
phones = []


@cb
def collect(ptr, n, e):
    if ptr and n > 0:
        audio.append(np.ctypeslib.as_array(ptr, shape=(n,)).copy())
    i = 0
    while e[i].type:
        if e[i].type == 7:
            phones.append((e[i].ph.decode(), e[i].msec / 1000))
        i += 1
    return 0


lib.espeak_SetSynthCallback(collect)


def say(words, speed=129):
    audio.clear()
    phones.clear()
    lib.espeak_SetParameter(1, speed, 0)
    lib.espeak_SetParameter(3, 57, 0)
    lib.espeak_SetParameter(4, 5, 0)
    b = words.encode("utf8")
    if lib.espeak_Synth(b, len(b) + 1, 0, 1, 0, 1, None, None):
        raise ValueError(words)
    lib.espeak_Synchronize()
    x = np.concatenate(audio).astype(np.float64) / 32768.0
    return x, phones.copy()
