import sys
d=open(sys.argv[1]).read().split()
n=int(d[0]);B=int(d[2])
A=[(float(d[3+4*i]),int(d[4+4*i]),int(d[5+4*i])) for i in range(n)]
order=sorted(range(n),key=lambda i:A[i][1]/A[i][2])
Q=sum(a[0] for a in A); kap=(Q+90*(n-1))/B
# cost (w units) to move element at rank k forward by 10 positions
vals=[]
for k in range(n):
    x=order[k]; c=0
    for m in range(max(0,k-10),k):
        j=order[m]; c+=A[x][1]*A[j][2]-A[j][1]*A[x][2]
    vals.append(-c*kap)
vals2=sorted(vals)
print("move-earlier-by-10 cost in w-units: quantiles", [round(vals2[int(q*(n-1))],1) for q in (0,0.1,0.25,0.5,0.75,0.9,1)])
print("by rank decile:", [round(sum(vals[i] for i in range(n*t//10,n*(t+1)//10))/(n//10),1) for t in range(10)])
