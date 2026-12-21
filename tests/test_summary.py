import json, pathlib, subprocess, sys, tempfile, unittest

class TestSummary(unittest.TestCase):
    def check_rows(self, rows):
        with tempfile.TemporaryDirectory() as tmp:
            p = pathlib.Path(tmp)/'test.csv'
            p.write_text('\n'.join(rows)+'\n', encoding='utf8')
            return subprocess.run([sys.executable,'scripts/summary.py',str(p)], capture_output=True,text=True)

    def setUp(self):
        self.rows = pathlib.Path('tests/example.csv').read_text().splitlines()

    def test_median(self):
        r = self.check_rows(self.rows)
        self.assertEqual(r.returncode,0,r.stderr)
        d=json.loads(r.stdout)[0]
        self.assertEqual([d[k] for k in ('n','min_s','median_s','max_s')],[5,.009,.010,.012])

    def test_missing(self):
        self.assertNotEqual(self.check_rows(self.rows[:-1]).returncode,0)

    def test_duplicate(self):
        self.assertNotEqual(self.check_rows(self.rows+self.rows[-1:]).returncode,0)

    def test_nan(self):
        self.assertNotEqual(self.check_rows(self.rows+['10000,seq,1,1,6,nan']).returncode,0)
