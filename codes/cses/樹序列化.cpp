//Euler tour (subtree is together)
void dfs(int u, int p){
    arr.push_back(u);
    in[u] = arr.size()-1;
    for(auto &v: adj[u]){
        if(v==p)    continue;
        dfs(v, u);
    }
    out[u] = arr.size()-1;
}

//find sum val of subtree using BIT
//modify val of node a
B.modify(in[a], x-val[a]); 
val[a] = x;
//query sum of subtree of node a
cout<<B.query(out[a])-B.query(in[a]-1)<<"\n";

//