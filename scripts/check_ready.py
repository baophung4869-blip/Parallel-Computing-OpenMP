"""Read-only project preflight. Does not install packages, edit files or invoke Git."""
import os
from pathlib import Path
import platform
import shutil
import sys

ROOT = Path(__file__).resolve().parents[1]
FILES = {
    'A1': ['src/a1/'+name for name in ('gen.c','gen.h','tuantu.c','tuantu.h','songsong.c',
            'songsong.h','songsong2.c','songsong2.h','schedules.c','schedules.h','main.c')]
          + ['tests/a1/test_gen.c','tests/a1/test_dot.c','scripts/build_a1.sh'],
    'A2 / known answers': ['src/a2/integrity.py','tests/a2/test_integrity.py'],
    'A2 / optional integrity lab': ['src/a2/'+x for x in ('diff.h','diff_seq.c','diff_omp.c','main.py')]
          + ['scripts/build_a2.sh','tests/a2/test_blocks.py'],
    'CUDA / optional': ['src/a2/diff_cuda.cu'],
    'Tools': ['run.sh','scripts/run.py','scripts/metrics.py','scripts/environment.py',
              'scripts/plot.py','tests/test_metrics.py','tests/test_plot.py']
}

def main():
    print('Python',platform.python_version(),platform.machine(),platform.system())
    print('Available logical CPUs:',len(os.sched_getaffinity(0)) if hasattr(os,'sched_getaffinity') else os.cpu_count())
    for name in ('git','gcc','bash','nvcc','nvidia-smi'):
        print(f'{name}: {shutil.which(name) or "not found"}')
    for part, files in FILES.items():
        missing=[f for f in files if not (ROOT/f).is_file() or not (ROOT/f).stat().st_size]
        print(f'{part}: {len(files)-len(missing)}/{len(files)} files')
        if missing:
            print('  next missing file:',missing[0])
    print('File counts are not test results. CUDA is optional for CPU runs.')
    if sys.version_info < (3,9) or not shutil.which('gcc') or not shutil.which('bash'):
        print('For CPU runs use Ubuntu/WSL with Python 3.9+, GCC and Bash.')
        return 1
    return 0

if __name__=='__main__':
    sys.exit(main())
