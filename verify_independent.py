
import itertools
def has_c6(n,edges):
 E=set(tuple(sorted(e)) for e in edges)
 for v in itertools.permutations(range(n),6):
  if v[0]!=min(v) or v[1]>v[5]: continue
  if all(tuple(sorted((v[i],v[(i+1)%6]))) in E for i in range(6)): return True
 return False
exp={1:1,2:2,3:8,4:64,5:1024,6:22690}
for n in range(1,7):
 edges=[(i,j) for i in range(n) for j in range(i+1,n)]
 cnt=sum(1 for mask in range(1<<len(edges))
         if not has_c6(n,[e for k,e in enumerate(edges) if mask>>k&1]))
 assert cnt==exp[n],(n,cnt)
# negative controls
assert has_c6(6,[(0,1),(1,2),(2,3),(3,4),(4,5),(5,0)])
assert not has_c6(6,[(0,1),(1,2),(2,3),(3,4),(4,5)])
assert exp[6]!=22691
print("PASS verify_independent59")
