"""Syllables and ornaments transcribed and adapted from the TRT Fidayda (Hüdayda) score.
One time unit = a sixteenth note. A note sustains to the next onset.
D is the reference degree. The lower-case tokens use the upper register.
See SCALE for the intervals of this arrangement in semitones.
The vocal is transposed to a robot baritone range.
"""

import re

SCALE = {
    "D": 0,
    "E": 1.11,
    "F": 3,
    "G": 5,
    "A": 7,
    "B": 8.52,
    "C": 10,
    "d": 12,
    "e": 13.11,
    "x": 16,
    "g": 17,
}
UNIT = 0.125
DURATION = 107
lines = [
    "Aman bulguru kaynatırlar",
    "Haydi bulguru kaynatırlar",
    "Yüksekte yaylatırlar",
    "Aman serinde yaylatırlar",
    "Haydi bizde âdet böyledir",
    "Aman bizde âdet böyledir",
    "Güzeli oynatırlar",
    "Aman çirkini söyletirler",
    "Fidayda da Ankaralım, fidayda",
    "Gitti de gelmedi, ne fayda",
    "Başını da yesin anam, bu sevda hayda",
    "Aman gökte yıldız elli olur",
    "Haydi gökte yıldız elli olur",
    "Ellisi de belli olur",
    "Aman ellisi de belli olur",
    "Haydi sevilecek güzelin",
    "Aman sevilecek güzelin",
    "Gözlerinden belli olur",
    "Aman gözlerinden belli olur",
    "Fidayda da Ankaralım, fidayda",
    "Gitti de gelmedi, ne fayda",
    "Başını da yesin anam, bu sevda",
    "Ayrılık var, ölüm var, ne fayda",
]
# (time, pitch). Separate syllable attacks below let the typed text control the diction.
A = "0C 1C 2d 4d 6d 8d 11.65x 12g 16g 17x 18e 20e 21d 24d"
B = "0C 1d 3d 4d 6d 8d 11.65x 12g 16g 17x 18e 20e 21d 24d"
C = "0d 4C 6d 8d 10d 14A 16A 18B 20C 22d 24C 25e 26d 27C 28B 29A 30G 31F"
D = "0A 1B 3A 4A 6G 8G 10G 11F 12F 12.5G 13F 13.5G 15E 16F 18G 19F 20E 20.5F 21E 21.5F 22E 23D 24D"
E = "0C 2C 4C 6d 8d 11.65x 12g 16g 17x 18e 19e 19.5x 20e 20.5x 21e 22d 24d"
F = "0g 1g 4g 6g 8g 10g 11x 12e 13d 14e 16x 19e 20e 20.5x 21e 21.5x 22e 23d 24d"
G = "0A 1A 4A 6A 7G 8G 9F 11G 12F 14E 16F 18G 19F 20E 20.5F 21E 21.5F 22E 23D 24D"
H = "0A 4A 6G 8G 9F 11G 12F 14E 16F 18G 19F 20E 20.5F 21E 21.5F 22E 23D 24D 26E 28F 30G"
I = "0A 2A 4A 6G 8G 9F 11G 12F 12.5G 13F 13.5G 14E 16F 18G 19F 20E 20.5F 21E 21.5F 22E 23D 24D"
J = "0A 2A 4A 6A 7G 8G 9F 10G 11G 12F 14E 16F 18G 19F 20E 20.5F 21E 21.5F 22E 23D 24D"
a1 = [0, 1.45, 4, 6, 8, 12, 16, 20, 24]
a2 = [0, 1.8, 4, 6, 8, 12, 16, 20, 24]
a3 = [4, 6, 8, 10, 16, 18, 24]
a4 = [0, 1.6, 4, 6, 8, 10, 16, 18, 24]
a5 = [0, 1.8, 4, 6, 8, 12, 16, 19.5, 24]
a6 = [0, 1.6, 4, 6, 8, 10.5, 16, 20, 24]
a7 = [0, 1.6, 4, 6, 8, 11, 12.5, 14.3, 16, 18, 24]
a8 = [0, 4, 6, 8, 12, 14, 16, 18.5, 24]


def notes(s):
    return [(float(a), SCALE[b]) for a, b in re.findall(r"([0-9.]+)([A-Za-z])", s)]


def vowels(word):
    return re.findall("[aeıioöuüâ]", word.replace("İ", "i").replace("I", "ı").lower())


def entry(i, mel, attacks, stop, lead):
    text = lines[i]
    assert len(vowels(text)) == len(attacks), (text, vowels(text), attacks)
    start = 6 + i * 4 + (4 if i >= 11 else 0)
    return start, text, notes(mel), attacks, stop, lead


# 0 turquoise, 1 red, 2 indigo, 3 chorus
song = [
    entry(*q)
    for q in [
        (0, A, a1, 29.7, 1),
        (1, B, a2, 28.0, 0),
        (2, C, a3, 31.6, 2),
        (3, D, a4, 29.8, 1),
        (4, E, a5, 29.6, 0),
        (5, F, a6, 28.1, 2),
        (6, C, a3, 31.55, 1),
        (7, D, a4, 29.72, 0),
        (8, G, a7, 29.8, 3),
        (9, H, a8, 31.5, 3),
        (10, I, [0, 2, 4, 6, 8, 10, 12, 14, 16, 18, 22, 25.5, 28], 31.8, 3),
        (11, A, [0, 1.45, 4, 6, 8, 12, 16, 18.2, 20.5, 24], 29.7, 2),
        (12, B, [0, 1.8, 4, 6, 8, 12, 16, 18, 20.5, 24], 28.0, 1),
        (13, C, [4, 6, 8, 10, 16, 18, 21, 24], 31.6, 0),
        (14, D, [0, 1.6, 4, 6, 8, 10, 16, 18, 21, 24], 29.8, 2),
        (15, E, a5, 29.6, 1),
        (16, F, a6, 28.1, 0),
        (17, C, [4, 6, 8, 10, 16, 18, 21, 24], 31.6, 2),
        (18, D, [0, 1.6, 4, 6, 8, 10, 16, 18, 21, 24], 29.72, 1),
        (19, G, a7, 29.8, 3),
        (20, H, a8, 31.5, 3),
        (21, I, [0, 2, 4, 6, 8, 10, 12, 14, 16, 18, 24], 30, 3),
        (22, J, [0, 2, 4, 6, 8, 10, 12, 16, 18, 24], 30.25, 3),
    ]
]
# Instrumental bars, Oyun kısmı and the four-note turnaround.
open1 = "0G 3A 4B 5C 6d 8C 12B 13A 14G 16A 19B 20C 22d 24C 28B 29A 30G 31A"
open2 = "0F 4E 5D 6E 8F 12E 13D 14E 15D 16D 22D 26D 30D"
pickup = "0G 3A 4B 5C 6d 8d 12d 14d"
instruments = [
    (
        0,
        notes(
            open1
            + " "
            + " ".join(
                str(32 + float(n)) + v
                for n, v in re.findall(r"([0-9.]+)([A-Za-z])", pickup)
            )
        ),
        48,
    ),
    (50, notes(open1), 32),
    (102, notes(open2), 32),
]
