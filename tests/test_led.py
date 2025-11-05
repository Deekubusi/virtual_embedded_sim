#!/usr/bin/env python3
import subprocess, sys, re

print("[TEST] Building project...")
ret = subprocess.run(["make"], capture_output=True, text=True)
print(ret.stdout)
if ret.returncode != 0:
    print(ret.stderr)
    sys.exit(1)

print("[TEST] Running LED app...")
run = subprocess.run(["./bin/led_app"], capture_output=True, text=True)
print(run.stdout)
if "TEST PASS" in run.stdout:
    print("[TEST] PASS")
    sys.exit(0)
else:
    print("[TEST] FAIL")
    sys.exit(1)
