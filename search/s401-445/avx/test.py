from subprocess import run
# Try each of the 36 positions of the maximal label 10 times. What is tested
# is the reconstruction of the given lines only, without checking their sums and products.
for seed in range(360):
    proc = run(['./test', str(seed)], text=True, capture_output=True, check=True)
    out = proc.stdout.splitlines()
    target = {tuple(map(int, row.split())) for row in proc.stderr.splitlines()}
    assert len(out) == 7
    a = [list(map(int, row.split())) for row in out[1:]]
    lines = a + list(zip(*a)) + [[a[i][i] for i in range(6)], [a[i][5-i] for i in range(6)]]
    assert target == {tuple(sorted(row)) for row in lines}
    values = sum(a, [])
    assert len(set(values)) == 36 and max(values) == 240
print('Control arrangements passed, 360 of 360.')
