"""Read-only audit of Brouwer table.html saved on the day, and three linked seed files."""
import itertools as it
import re
from pathlib import Path

text=Path('table.html').read_text()
seeds={}
for d in (14,16,18):
    table=text.split(f'<a name="d{d}">')[1].split('</table>')[0]
    rows=re.findall(r'<tr[^>]*>(.*?)</tr>',table,re.S)
    start=int(re.findall(r'<th>(\d+)</th>',rows[0])[0])
    for row in rows:
        n=re.match(r'\s*<th>(\d+)</th>',row)
        if not n: continue
        n=int(n[1])
        if n>32:continue
        for w,cell in enumerate(re.findall(r'<td[^>]*>(.*?)</td>',row,re.S),start):
            cell=re.sub(r'<sup>.*?</sup>|<!--.*?-->|<[^>]+>','',cell,flags=re.S).strip()
            m=re.match(r'([0-9]+)',cell)
            if m and w<=n:seeds[n,w]=max(seeds.get((n,w),0),int(m[1]))
print("seed cells, incumbent:",len(seeds),seeds[29,13]);assert seeds[29,13]==38
def close(m):
    changed=True
    while changed:
        changed=False
        for (n,w),v in list(m.items()):
            moves=[(n,n-w,v)]
            if n<32:moves.extend([(n+1,w,v),(n+1,w+1,v)])
            if w:moves.append((n-1,w-1,(v*w+n-1)//n))
            if n>w:moves.append((n-1,w,(v*(n-w)+n-1)//n))
            for a,b,c in moves:
                if m.get((a,b),0)<c:m[a,b]=c;changed=True
    return m.get((29,13),0)
print("arithmetic closure",close(seeds.copy()))
print("closure without target", close({k:v for k,v in seeds.items() if k not in [(29,13),(29,16)]}))

def verify(xs,n,w,count):
    assert len(xs)==count and len(set(xs))==count
    assert all(0<=x<2**n and x.bit_count()==w for x in xs)
    assert all((x^y).bit_count()>=14 for x,y in it.combinations(xs,2))
def shorten(xs,n,w,removed):
    best=0
    for coords in it.combinations(range(n),removed):
        pats={}
        for x in xs:
            pat=tuple((x>>j)&1 for j in coords)
            if w-sum(pat) in [13,16]:pats[pat]=pats.get(pat,0)+1
        best=max(best,max(pats.values(),default=0))
    return best
xs=[int(l,2) for l in Path('parent30.txt').read_text().splitlines()]
verify(xs,30,13,46);print("best shortening 30,14,13",shorten(xs,30,13,1))
xs=[int(l,16) for l in Path('parent31.txt').read_text().splitlines() if l and not l.startswith('$')]
verify(xs,31,14,75);print("best shortening 31,14,14",shorten(xs,31,14,2))
lines=Path('source29w14.txt').read_text().strip().splitlines()
assert lines[0]=='$EXEC cycle'
xs=sorted({int(row[i:]+row[:i],2) for row in lines[1:] for i in range(29)})
verify(xs,29,14,58)
for k in (1,2,3):
    best=max(sum((x^mask).bit_count()==13 for x in xs) for pos in it.combinations(range(29),k)
             for mask in [sum(1<<j for j in pos)])
    print("flip",k,"coordinates in 58-word code and select weight 13:",best)
