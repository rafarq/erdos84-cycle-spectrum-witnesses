// Exploratory witness construction for Erdős #84. C++17, no dependencies.
// Input: checked Program A/B witness sets; output: explicitly labelled witnesses.
// Adding one vertex w with neighbors T adds exactly {2 + length(P)} over all
// simple u-v paths P in the old graph for unordered u,v in T.
#include <algorithm>
#include <array>
#include <cassert>
#include <cstdint>
#include <fstream>
#include <iostream>
#include <map>
#include <sstream>
#include <stdexcept>
#include <string>
#include <utility>
#include <vector>
using U = uint32_t;
struct Graph {
    int n=0;
    std::array<U,25> adj{};
    void add(int u,int v){adj[u]|=1u<<v; adj[v]|=1u<<u;}
    void del(int u,int v){adj[u]&=~(1u<<v); adj[v]&=~(1u<<u);}
};
int take(U& l){int i=__builtin_ctz(l); l &= l-1; return i;}
using Paths=std::array<std::array<U,25>,25>;
void pathdfs(const Graph& g, int s, int v, U visited, int len, Paths& pp){
    if(v>s) pp[s][v]|=1u<<(len+2);
    U next=g.adj[v]&~visited;
    while(next){int w=take(next);pathdfs(g,s,w,visited|(1u<<w),len+1,pp);}
}
void cycle_dfs(const Graph& g,int start,int v,U visited,int len,U& out){
    if(len>=3 && (g.adj[v]&(1u<<start))) out|=1u<<len;
    U next=g.adj[v]&~visited&~((2u<<start)-1);
    while(next){int w=take(next);cycle_dfs(g,start,w,visited|(1u<<w),len+1,out);}
}
U spectrum(const Graph& g){U out=0;for(int s=0;s<g.n;++s)cycle_dfs(g,s,s,1u<<s,1,out);return out;}
Graph readrow(std::istringstream& is,bool hasa){
    Graph g; if(hasa) is>>g.n;
    for(std::string e;is>>e;){auto p=e.find('-');assert(p!=std::string::npos);
        int u=std::stoi(e.substr(0,p)),v=std::stoi(e.substr(p+1));
        assert(u>=0&&v>=0&&u!=v&&u<25&&v<25&&!(g.adj[u]&(1u<<v)));
        g.add(u,v); g.n=std::max({g.n,u+1,v+1});}
    return g;
}
void write(std::ostream& os,U m,const Graph& g){
    os<<m<<' '<<g.n;
    for(int u=0;u<g.n;++u)for(int v=u+1;v<g.n;++v)if(g.adj[u]&(1u<<v))os<<' '<<u<<'-'<<v;
    os<<'\n';
}
int main(int ac,char** av){
    if(ac!=6){std::cerr<<"Usage: add_vertex n Afile Bfile previous-or-dash mode (core, core-uncapped, all, or split)\n";return 2;}
    int n=std::stoi(av[1]); assert(n>=3&&n<=24);
    std::map<U,Graph> known;
    std::vector<std::pair<U,Graph>> seeds;
    auto load=[&](const char* f,bool hasa,bool seed){
        std::ifstream fs(f);if(!fs)throw std::runtime_error("missing input");
        for(std::string l;std::getline(fs,l);){ if(l.empty()||l[0]=='#')continue;
            std::istringstream row(l); U m; row>>m; assert(row);
            Graph g=readrow(row,hasa);assert(g.n<=(seed?n-1:n));
            known.try_emplace(m,g);
            if(seed)seeds.emplace_back(m,g);
        }
    };
    load(av[2],true,true);if(std::string(av[3])!="-")load(av[3],false,true);if(std::string(av[4])!="-")load(av[4],true,false);
    U full=(2u<<n)-8;
    Graph complete;complete.n=n;for(int v=0;v<n;++v)for(int u=0;u<v;++u)complete.add(u,v);
    known.try_emplace(full,complete);
    int c=0;
    std::string mode=av[5];
    assert(mode=="core"||mode=="core-uncapped"||mode=="all"||mode=="split");
    bool split=mode=="split",all=mode=="all"||split,uncapped=mode=="core-uncapped";
    for(auto& [m,g]:seeds){
        if(++c%500==0)std::cerr<<c<<" seeds, "<<known.size()<<" masks\n";
        if(g.n<n-1)continue; // restrict to one-vertex lifts of seed graphs listed on n-1 vertices
        const U oldfull=(1u<<n)-8;
        if(m==oldfull)continue;
        int twiceEdges=0; for(U e:g.adj)twiceEdges+=__builtin_popcount(e);
        if(!uncapped && twiceEdges>64)continue; // search cap only; no exclusion is inferred.
        Paths pp{};
        for(int s=0;s<g.n-1;++s)pathdfs(g,s,s,1u<<s,0,pp);
        auto put=[&](U spec,U neighbors){ if(known.count(spec))return;
            Graph h=g;int w=h.n++;while(neighbors){int q=take(neighbors);h.add(q,w);}
            known.emplace(spec,h);
        };
        for(int u=0;u<g.n;++u)for(int v=u+1;v<g.n;++v){
            U mask=m|pp[u][v], uv=(1u<<u)|(1u<<v);
            put(mask,uv);
            for(int w=v+1;w<g.n;++w){
                U t=mask|pp[u][w]|pp[v][w], vw=uv|(1u<<w);
                put(t,vw);
                if(all) for(int x=w+1;x<g.n;++x){
                    U p=t|pp[u][x]|pp[v][x]|pp[w][x], xs=vw|(1u<<x);
                    put(p,xs);
                    for(int y=x+1;y<g.n;++y)
                        put(p|pp[u][y]|pp[v][y]|pp[w][y]|pp[x][y],xs|(1u<<y));
                }
            }
        }
        for(int u=0;u<g.n;++u)for(int v=u+1;v<g.n;++v)if(g.adj[u]&(1u<<v)){
            Graph h=g;int w=h.n++;h.del(u,v);h.add(u,w);h.add(v,w);
            U q=spectrum(h);known.try_emplace(q,h);
        }
        if(split) for(int u=0;u<g.n;++u){
            U near=g.adj[u]; int degree=__builtin_popcount(near);
            if(degree<4||degree>7)continue;
            U first=near&-near;
            for(U part=(near-1)&near;part;part=(part-1)&near){
                if(part&first||__builtin_popcount(part)<2||degree-__builtin_popcount(part)<2)continue;
                Graph h=g;int w=h.n++;h.add(u,w);
                U move=part;while(move){int v=take(move);h.del(u,v);h.add(v,w);}
                U q=spectrum(h);known.try_emplace(q,h);
            }
        }
    }
    for(const auto& [k,g]:known)write(std::cout,k,g);
    std::cerr<<"total="<<known.size()<<'\n';
}
