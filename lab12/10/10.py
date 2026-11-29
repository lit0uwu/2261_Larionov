#!/usr/bin/env python3

import math


class Point:
    def __init__(self, x, y):
        self.x = x
        self.y = y

    def __str__(self):
        return '(' + str(self.x) + ', ' + str(self.y) + ')'


class Rectangle:
    def __init__(self, a, b):
        self.topleft = a
        self.bottomright = b

    def __str__(self):
        return '|' + str(self.topleft) + '-' + str(self.bottomright) + '|'

    def square(self):
        return abs((self.topleft.x - self.bottomright.x) *
                   (self.topleft.y - self.bottomright.y))


class Segment:
    def __init__(self, p1, p2):
        self.p1 = p1
        self.p2 = p2

    def __str__(self):
        return '[' + str(self.p1) + '-' + str(self.p2) + ']'

    def length(self):
        return math.hypot(self.p1.x - self.p2.x, self.p1.y - self.p2.y)


s = Segment(Point(0, 0), Point(3, 4))
print(s)
print(s.length())

r = Rectangle(Point(0, 10), Point(10, 0))
print(type(r).__name__)
print(r)
print(r.square())

r.p1, r.p2 = r.topleft, r.bottomright
del r.topleft, r.bottomright
r.__class__ = Segment

print(type(r).__name__)
print(r)
print(r.length())

try:
    print(r.square())
except AttributeError as e:
    print('Ошибка:', e)
