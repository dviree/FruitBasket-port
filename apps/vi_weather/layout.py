#!/usr/bin/env python3
"""VI Weather: Choose the weather and the snow of VIREE VI. The rows are app.c's, the look ../viree/look.py's."""
import os, sys
sys.path.insert(0, os.path.join(os.path.dirname(os.path.abspath(__file__)), '../viree'))
from look import make

app = make('VI Weather', 'vi_weather', 'weather', 'Choose the weather and the snow of VIREE VI', rows=10)

if __name__ == '__main__':
    app.main()
