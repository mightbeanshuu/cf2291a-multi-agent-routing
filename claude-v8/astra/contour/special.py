sub('double pay=(steer&&n>=180&&gStar<0)?','double pay=(steer&&n>=180&&gStar<0&&gK0)?')
sub('book.resize((size_t)W*n);','book.resize(pay?(size_t)W*n:1);')
sub('book.data()+z*n','book.data()+(X.bonus?z*n:0)',3)
