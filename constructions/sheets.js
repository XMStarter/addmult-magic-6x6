// Reads AddMult8_32.xls of multimagie.com in the memory of a browser tab and analyses the 42 squares.
// Run it in the console of any page of http://www.multimagie.com (same origin as the file).
// Nothing is saved or executed: the bytes are parsed here as data (an OLE2 container with BIFF8 records).
// Result of readXls: { size, sheets: [{ name, title, author, n, A (n x n), lines (2n+2), sheetS, sheetMax }] }.
// On every sheet the square is stored as constants from row 7 and column 0 on. Sums, products and the header values
// are formulas; their stored values are not taken into the square.

async function readXls(url) {
  const buf = new Uint8Array(await (await fetch(url)).arrayBuffer());
  const dv = new DataView(buf.buffer);
  const sig = [0xD0, 0xCF, 0x11, 0xE0, 0xA1, 0xB1, 0x1A, 0xE1];
  if (!sig.every((b, i) => buf[i] === b)) throw new Error('not an OLE2 file');
  const ssz = 1 << dv.getUint16(30, true);
  const nFat = dv.getUint32(44, true), dirStart = dv.getUint32(48, true), cutoff = dv.getUint32(56, true);
  const nDifat = dv.getUint32(72, true);
  if (nDifat !== 0 || nFat > 109) throw new Error('large DIFAT is not supported');
  const secOff = k => (k + 1) * ssz;
  const fat = [];
  for (let i = 0; i < nFat; i++) { const s = dv.getUint32(76 + 4 * i, true); for (let j = 0; j < ssz / 4; j++) fat.push(dv.getUint32(secOff(s) + 4 * j, true)); }
  const chain = (start, size) => {
    const parts = []; let s = start, guard = 0;
    while (s < 0xFFFFFFFC) { parts.push(buf.subarray(secOff(s), secOff(s) + ssz)); s = fat[s]; if (++guard > fat.length) throw new Error('FAT loop'); }
    const out = new Uint8Array(parts.length * ssz); parts.forEach((p, i) => out.set(p, i * ssz));
    return size === undefined ? out : out.subarray(0, size);
  };
  const dir = chain(dirStart), ddv = new DataView(dir.buffer, dir.byteOffset, dir.byteLength);
  let wb = null;
  for (let o = 0; o + 128 <= dir.length; o += 128) {
    const nl = ddv.getUint16(o + 64, true); if (nl < 2) continue;
    let name = ''; for (let i = 0; i < nl - 2; i += 2) name += String.fromCharCode(ddv.getUint16(o + i, true));
    if (dir[o + 66] === 2 && (name === 'Workbook' || name === 'Book')) wb = { start: ddv.getUint32(o + 116, true), size: ddv.getUint32(o + 120, true) };
  }
  if (!wb) throw new Error('no Workbook stream');
  if (wb.size < cutoff) throw new Error('mini stream is not supported');
  const w = chain(wb.start, wb.size), wv = new DataView(w.buffer, w.byteOffset, w.byteLength);

  // BIFF8 records
  const rec = pos => ({ id: wv.getUint16(pos, true), len: wv.getUint16(pos + 2, true), data: pos + 4 });
  const bound = []; let sst = [];
  for (let pos = 0; pos + 4 <= w.length;) {
    const r = rec(pos);
    if (r.id === 0x0085) {
      const off = wv.getUint32(r.data, true), cch = w[r.data + 6], fl = w[r.data + 7]; let name = '';
      for (let i = 0; i < cch; i++) name += String.fromCharCode(fl & 1 ? wv.getUint16(r.data + 8 + 2 * i, true) : w[r.data + 8 + i]);
      bound.push({ name, off });
    } else if (r.id === 0x00FC) {
      // SST and its CONTINUE records
      const segs = [[r.data, r.data + r.len]]; let q = r.data + r.len;
      while (q + 4 <= w.length && wv.getUint16(q, true) === 0x003C) { const l = wv.getUint16(q + 2, true); segs.push([q + 4, q + 4 + l]); q += 4 + l; }
      let si = 0, p = segs[0][0];
      const need = () => { while (p >= segs[si][1]) { si++; if (si >= segs.length) throw new Error('SST overrun'); p = segs[si][0]; } };
      const u8 = () => { need(); return w[p++]; };
      const u16 = () => { const a = u8(), b = u8(); return a | (b << 8); };
      const u32 = () => { const a = u16(), b = u16(); return a + b * 65536; };
      u32(); const uniq = u32();
      for (let k = 0; k < uniq; k++) {
        let cch = u16(), fl = u8(); const runs = fl & 8 ? u16() : 0, ext = fl & 4 ? u32() : 0; let s = '';
        while (cch > 0) {
          if (p >= segs[si][1]) { si++; p = segs[si][0]; fl = (fl & ~1) | (w[p++] & 1); }
          if (fl & 1) { s += String.fromCharCode(w[p] | (w[p + 1] << 8)); p += 2; } else s += String.fromCharCode(w[p++]);
          cch--;
        }
        for (let i = 0; i < 4 * runs + ext; i++) u8();
        sst.push(s);
      }
    }
    pos = r.data + r.len;
    if (r.id === 0x000A) break;   // end of the global section
  }
  const rk = v => { let x; if (v & 2) x = v >> 2; else { const b = new DataView(new ArrayBuffer(8)); b.setUint32(4, v & 0xFFFFFFFC, true); x = b.getFloat64(0, true); } return v & 1 ? x / 100 : x; };
  const sheets = [];
  for (const b of bound) {
    const nums = new Map(), forms = new Map(), strs = new Map();   // constants, formula values, strings
    for (let pos = b.off; pos + 4 <= w.length;) {
      const r = rec(pos), d = r.data;
      if (r.id === 0x0203) nums.set(wv.getUint16(d, true) + ',' + wv.getUint16(d + 2, true), wv.getFloat64(d + 6, true));
      else if (r.id === 0x027E) nums.set(wv.getUint16(d, true) + ',' + wv.getUint16(d + 2, true), rk(wv.getUint32(d + 6, true)));
      else if (r.id === 0x00BD) { const row = wv.getUint16(d, true), c0 = wv.getUint16(d + 2, true), cnt = (r.len - 6) / 6; for (let i = 0; i < cnt; i++) nums.set(row + ',' + (c0 + i), rk(wv.getUint32(d + 4 + 6 * i + 2, true))); }
      else if (r.id === 0x0006) { if (!(w[d + 12] === 0xFF && w[d + 13] === 0xFF)) forms.set(wv.getUint16(d, true) + ',' + wv.getUint16(d + 2, true), wv.getFloat64(d + 6, true)); }
      else if (r.id === 0x00FD) strs.set(wv.getUint16(d, true) + ',' + wv.getUint16(d + 2, true), sst[wv.getUint32(d + 6, true)]);
      pos = d + r.len;
      if (r.id === 0x000A) break;
    }
    let n = 0; while (nums.has('7,' + n)) n++;
    const A = []; let ok = n > 0;
    for (let r = 0; r < n && ok; r++) { const row = []; for (let c = 0; c < n; c++) { const v = nums.get((7 + r) + ',' + c); if (v === undefined || !Number.isInteger(v)) { ok = false; break; } row.push(v); } A.push(row); }
    if (!ok) throw new Error('sheet ' + b.name + ': the grid at rows 7.. is not a full integer square');
    const lines = A.map(r => r.slice());
    for (let c = 0; c < n; c++) lines.push(A.map(r => r[c]));
    lines.push(A.map((r, i) => r[i])); lines.push(A.map((r, i) => r[n - 1 - i]));
    sheets.push({ name: b.name, title: strs.get('0,0') || '', author: strs.get('1,0') || '', n, A, lines, sheetS: forms.get('3,1'), sheetMax: forms.get('5,1') });
  }
  return { size: buf.length, sheets };
}

// The lines: sums (numbers) and products (BigInt).
function checkSquare(sh) {
  const sum = l => l.reduce((a, b) => a + b, 0), prod = l => l.reduce((a, b) => a * BigInt(b), 1n);
  const n = sh.n, S = sum(sh.lines[0]), P = prod(sh.lines[0]);
  const okS = sh.lines.map(l => sum(l) === S), okP = sh.lines.map(l => prod(l) === P);
  const semi = okS.slice(0, 2 * n).every(x => x) && okP.slice(0, 2 * n).every(x => x);
  const cells = sh.A.flat();
  return { S, P, semi, diagS: okS.slice(2 * n), diagP: okP.slice(2 * n), distinct: new Set(cells).size === n * n, max: Math.max(...cells) };
}

// Multiplication table n x n: entries = { u*w/x0 }, where x0 is the smallest entry. "cut" means that the step limit was hit.
function findTable(sh, stepLimit = 30000) {
  const n = sh.n, V = sh.A.flat().slice().sort((a, b) => a - b), VS = new Set(V), x0 = V[0];
  const N = new Map(); for (const u of V) { const s = new Set(); for (const w of V) { const t = u * w; if (t % x0 === 0 && VS.has(t / x0)) s.add(w); } N.set(u, s); }
  const cand = V.filter(u => N.get(u).size >= n); let sol = null, steps = 0;
  const rec = (U, W, start) => {
    if (sol || steps++ > stepLimit) return;
    if (U.length === n) { if (W.length !== n) return; const pr = new Set(); for (const u of U) for (const w of W) pr.add(u * w / x0); if (pr.size === n * n && [...pr].every(v => VS.has(v))) sol = [U.slice(), W.slice()]; return; }
    for (let i = start; i < cand.length; i++) { const Nu = N.get(cand[i]); const W2 = W.filter(w => Nu.has(w)); if (W2.length < n) continue; U.push(cand[i]); rec(U, W2, i + 1); U.pop(); if (sol) return; }
  };
  rec([x0], V.slice(), 1);
  if (!sol) return { table: false, cut: steps > stepLimit, cand: cand.length };
  const gcd = (a, b) => { while (b) [a, b] = [b, a % b]; return a; };
  const gU = sol[0].reduce(gcd), gW = sol[1].reduce(gcd);
  const a = sol[0].map(u => u / gU).sort((x, y) => x - y), b = sol[1].map(w => w / gW).sort((x, y) => x - y), c = gU * gW / x0;
  const ia = new Map(), ib = new Map();
  a.forEach((x, i) => b.forEach((y, j) => { ia.set(x * y * c, i); ib.set(x * y * c, j); }));
  return { table: true, a, b, c, ia, ib };
}

// Arrangement of a table: Latin (every a and every b once on a line) or mirror
// (on a line one half H of the factors occurs twice; H and c - H together are the whole set).
function classify(sh, t) {
  const n = sh.n, groups = { rows: sh.lines.slice(0, n), cols: sh.lines.slice(n, 2 * n), diags: sh.lines.slice(2 * n) };
  const res = {};
  for (const [g, L] of Object.entries(groups)) for (const [nm, arr, idx] of [['A', t.a, t.ia], ['B', t.b, t.ib]]) {
    let latin = 0, pure = 0; const halves = new Set();
    for (const l of L) { const cnt = new Array(n).fill(0); for (const v of l) cnt[idx.get(v)]++; if (cnt.every(x => x === 1)) latin++; else if (cnt.every(x => x === 0 || x === 2)) { pure++; halves.add(arr.filter((_, i) => cnt[i] === 2).join(',')); } }
    const cM = arr[0] + arr[n - 1];
    const hs = [...halves].map(k => { const H = k.split(',').map(Number); return { H, sumOk: 2 * H.reduce((x, y) => x + y, 0) === (n / 2) * cM, prodOk: H.reduce((x, y) => x * BigInt(y), 1n) === H.reduce((x, y) => x * BigInt(cM - y), 1n) }; });
    res[g + nm] = { latin, pure, of: L.length, halves: hs };
  }
  return res;
}

// Six columns and the rows with equal sums and products on them (a 6x6 subsquare needs six such rows).
// Returns a histogram: the number of column sets whose largest group of rows has size 1, 2, 3, ...
// Products are compared modulo the prime 67108859, which can only increase the groups.
function sub6(sh) {
  const M1 = 67108859, n = sh.n, A = sh.A, Am = A.map(r => r.map(v => v % M1));
  const hist = new Array(8).fill(0), C = [0, 1, 2, 3, 4, 5], keys = new Float64Array(n);
  for (;;) {
    for (let r = 0; r < n; r++) { let s = 0, p = 1; for (let k = 0; k < 6; k++) { s += A[r][C[k]]; p = (p * Am[r][C[k]]) % M1; } keys[r] = s * 67108864 + p; }
    keys.sort(); let best = 1, run = 1;
    for (let i = 1; i < n; i++) { if (keys[i] === keys[i - 1]) { run++; if (run > best) best = run; } else run = 1; }
    hist[Math.min(best, 7)]++;
    let i = 5; while (i >= 0 && C[i] === n - 6 + i) i--; if (i < 0) break; C[i]++; for (let j = i + 1; j < 6; j++) C[j] = C[j - 1] + 1;
  }
  return hist;
}

// A complete run:
//   window.__xls2 = await readXls('/AddMult8_32.xls');
//   __xls2.sheets.map(sh => { const c = checkSquare(sh), t = findTable(sh); return [sh.name, sh.n, c.S, c.max, c.semi, c.diagS, c.diagP, t.table]; });
