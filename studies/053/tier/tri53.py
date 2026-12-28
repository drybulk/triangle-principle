from tri52 import Probe,Pin

class CueConfirm(Probe):
    policy=b"cueConfirm"

class MissConfirm(Probe):
    policy=b"missConfirm"

class AbsentConfirm(Probe):
    policy=b"absentConfirm"
