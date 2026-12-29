#!/usr/bin/env python3
"""VI Race: Drive the race, rivals and Race Assist of VIREE VI. The rows are app.c's, the look ../viree/look.py's."""
import os, sys
sys.path.insert(0, os.path.join(os.path.dirname(os.path.abspath(__file__)), '../viree'))
from look import make

app = make('VI Race', 'vi_race', 'race', 'Drive the race, rivals and Race Assist of VIREE VI', rows=22)

if __name__ == '__main__':
    app.main()
