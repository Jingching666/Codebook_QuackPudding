#include<iostream>
#include<vector>
#include<algorithm>
using namespace std;

// Node -> degree, num

int n,a,b;
int root = 0,ans = 0;

vector<int> child[200002];
