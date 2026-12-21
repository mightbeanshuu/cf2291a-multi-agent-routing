after('Ye(X,c.pl,t,lo,d,book.data()+z*n);',r'''
if(X.bonus&&!(ui%127)){
 short tmp[512];int w[512];double ds[2];
 fbFull(X,c.pl,c.YK,tmp,ds,w);
 if(fabs(d[0]-ds[0])>1e-7||fabs(d[1]-ds[1])>1e-7){fprintf(stderr,"value divergence at %d %.12g %.12g\n",k,d[0]-ds[0],d[1]-ds[1]);exit(61);}
 for(int y=0;y<n;y++)if(!placed(c,y)&&(tmp[y]!=lo[y]||book[z*n+y]!=w[y])){fprintf(stderr,"claim divergence at %d %d %d %d %d %d\n",k,y,tmp[y],lo[y],book[z*n+y],w[y]);exit(62);}
}
''')
before('z=fr.back();','if(fr.empty())exit(63);')
