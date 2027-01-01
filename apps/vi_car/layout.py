#!/usr/bin/env python3
"""VI Car: Auto Drive, cheats, armour and money of VIREE VI. The rows are app.c's, the look ../viree/look.py's."""
import os, sys
sys.path.insert(0, os.path.join(os.path.dirname(os.path.abspath(__file__)), '../viree'))
from look import make

app = make('VI Car', 'vi_car', 'car', 'Auto Drive, cheats, armour and money of VIREE VI', rows=28)

if __name__ == '__main__':
    app.main()
