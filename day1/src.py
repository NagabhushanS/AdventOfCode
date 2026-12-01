import os, sys

f = open('input.txt', 'r')

v = {}

for line in f:
    id = int(line.strip())
    if id in v:
        v[id] += 1
    else:
        v[id] = 1

maxInt1 = -1
maxFreq1 = 0
maxInt2 = -1
maxFreq2 = 0
maxInt3 = -1
maxFreq3 = 0

for id, freq in v.items():
    if freq >= maxFreq1:
        maxInt3 = maxInt2
        maxFreq3 = maxFreq2
        maxInt2 = maxInt1
        maxFreq2 = maxFreq1
        maxFreq1 = freq
        maxInt1 = id
    elif freq >= maxFreq2:
        maxInt3 = maxInt2
        maxFreq3 = maxFreq2
        maxFreq2 = freq
        maxInt2 = id
    elif freq >= maxFreq3:
        maxFreq3 = freq
        maxInt3 = id

print(maxInt1*maxInt2*maxInt3)