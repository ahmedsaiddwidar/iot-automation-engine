"""Put the compiled module (built into ../build) on sys.path for pytest."""
import os
import sys

ROOT = os.path.dirname(os.path.dirname(__file__))
sys.path.insert(0, os.path.join(ROOT, "build"))
