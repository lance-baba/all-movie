# inward time 24fps. Brisk push then slide to rest.
moves={'r':(0,70,21),'b':(1,42,16),'y':(2,14,11),'Y':(2,70,21)}
def path(k):
 col,end,n=moves[k]
 return [(col,round(end-(end+22)*(1-i/n)**1.58)) for i in range(n+1)]
