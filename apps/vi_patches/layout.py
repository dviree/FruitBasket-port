#!/usr/bin/env python3
"""VI Patches: Turn the patches of VIREE VI on and off. The rows are app.c's, the look ../viree/look.py's."""
import os, sys
sys.path.insert(0, os.path.join(os.path.dirname(os.path.abspath(__file__)), '../viree'))
from look import make

app = make('VI Patches', 'vi_patches', 'patches', 'Turn the patches of VIREE VI on and off', rows=24)

if __name__ == '__main__':
    app.main()
