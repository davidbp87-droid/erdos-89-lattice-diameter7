import subprocess, json, re
records={10:24,11:27,12:27,13:31,14:34,15:37,16:37,17:42,18:45,19:48,20:49}
out={}
for m,rec in records.items():
    # m=19 sharp example uses palette first19 with 48 replaced by 49:
    # search all 20 palettes of size19 for a 48-clique (first found).
    K=20 if m==19 else m
    txt=subprocess.check_output(["./sweep",str(m),str(K),str(rec)],text=True)
    line=[l for l in txt.splitlines() if l.startswith("FOUND")][0]
    pts=[[int(a),int(b)] for a,b in re.findall(r"\((-?\d+),(-?\d+)\)",line)]
    assert len(pts)==rec,(m,pts)
    ds=sorted({(a-c)**2+(a-c)*(b-d)+(b-d)**2 for i,(a,b) in enumerate(pts) for c,d in pts[i+1:]})
    out[str(m)]={"size":rec,"points":sorted(pts),"squared_distances":ds,"diameter_squared":max(ds)}
    print(m,rec,ds)
json.dump(out,open("examples.json","w"),indent=1)
