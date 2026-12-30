#!/usr/bin/env python3
"""VI Radio: Your own music in the game with VIREE VI. The rows are app.c's, the look ../viree/look.py's."""
import os, sys
sys.path.insert(0, os.path.join(os.path.dirname(os.path.abspath(__file__)), '../viree'))
from look import make

app = make('VI Radio', 'vi_radio', 'radio', 'Your own music in the game with VIREE VI', rows=12)

if __name__ == '__main__':
    app.main()
