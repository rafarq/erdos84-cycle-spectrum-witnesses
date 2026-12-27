#include <cstdio>
#include <fstream>
#include <string>
#include <sstream>
#include <set>
#include <vector>
#include <algorithm>
#include <cstdlib>
#include <cstdint>
using namespace std;
using mask=uint32_t;
vector<vector<unsigned>> links;
vector<bool> visited;
mask found=0, full=0;
void visit(unsigned start,unsigned first,unsigned v,unsigned depth){
 if(found==full)return;
 for(auto w : links[v]) {
  if(w==start) { if(depth>=3 && v>first) found |= mask(1)<<depth; }
  else if(w>start&&!visited[w]) {visited[w]=true;visit(start,first,w,depth+1);visited[w]=false;}
 }
}
int main(int argc,char**argv){
 if(argc!=3)return 2; unsigned N=stoi(argv[1]); if(N>24)return 2; ifstream f(argv[2]); if(!f)return 2;
 set<mask> spectra; size_t withN=0, row=0; string line;
 while(getline(f,line)){
  ++row; istringstream in(line); mask reported; unsigned n; if(!(in>>reported>>n)||n>N||!spectra.insert(reported).second)return 3;
  links.assign(n,{}); visited.assign(n,false); string edge; set<pair<unsigned,unsigned>> seen;
  while(in>>edge){
   auto dash=edge.find('-');size_t end1,end2;
   if(dash==string::npos)return 5;
   unsigned u=stoul(edge.substr(0,dash),&end1),v=stoul(edge.substr(dash+1),&end2);
   if(end1!=dash || end2!=edge.size()-dash-1||u>=n||v>=n||u==v||!seen.emplace(min(u,v),max(u,v)).second)return 6;
   links[u].push_back(v);links[v].push_back(u);
  }
  found=0; full=n>=3 ? ((mask(1)<<(n+1))-8) : 0;
  for(unsigned v=0;v<n&&found!=full;++v){visited[v]=true;for(auto first:links[v])if(first>v){visited[first]=true;visit(v,first,first,2);visited[first]=false;}visited[v]=false;}
  if(found!=reported){fprintf(stderr,"bad row %zu: computed %u reported %u\n",row,found,reported);return 7;}
  withN+=bool(found&(mask(1)<<N));
 }
 if(!f.eof()||spectra.empty())return 8;
 printf("Order %u: independent simple cycle DFS verified %zu distinct masks, %zu include length %u\n",N,spectra.size(),withN,N);
}
