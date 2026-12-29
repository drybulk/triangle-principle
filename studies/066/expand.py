"""Generate a width-only build of the pinned header chain."""
from pathlib import Path
import re
names=[44,46,47,49,50,52,57,58,59,60]
with open('tmp/wide.hpp','w') as f:
    print('#pragma once\n#include <bits/stdc++.h>\nnamespace wide {',file=f)
    for j in names:
        p=Path(f'../{j:03}')/('engine.hpp' if j==44 else 'policy.hpp')
        s='\n'.join(l for l in p.read_text().splitlines() if not l.startswith('#'))
        print(re.sub(r'\b40\b','48',s).replace('==2880','==3840'),file=f)
    print('}',file=f)
