// Independent witness verifier: subset dynamic programming, C++17.
// P[S] is a bit mask of endpoints of simple paths with vertex set S,
// starting at min(S). Extend exactly to unvisited vertices > min(S).
#include <array>
#include <cstdint>
#include <fstream>
#include <iostream>
#include <sstream>
#include <stdexcept>
#include <string>
#include <unordered_set>
#include <vector>
using U=uint32_t;
struct G { int n=0; std::array<U,25> a{}; };
int pop(U& b){int v=__builtin_ctz(b);b&=b-1;return v;}
U lengths(const G& g, std::vector<U>& tab){
    U result=0, full=(2u<<g.n)-8, vb=(1u<<g.n)-1;
    if(g.n<3)return 0;
    std::vector<U> curr,next;
    for(int s=0;s<g.n-2;++s){
        U low=(2u<<s)-1, base=1u<<s;
        tab[base]=base; curr.assign(1,base);
        for(int sz=1;!curr.empty();++sz){
            next.clear();
            for(U w:curr){
                U es=tab[w];tab[w]=0;
                if(sz>=3&&(es&g.a[s]))result|=1u<<sz;
                U near=0; while(es)near|=g.a[pop(es)];
                near&=vb&~(low|w);
                while(near){U z=near&-near;near^=z;U ww=w|z;if(!tab[ww])next.push_back(ww);tab[ww]|=z;}
            }
            if(result==full){for(U w:next)tab[w]=0;return result;}
            curr.swap(next);
        }
    }
    return result;
}
int main(int argc,char** argv){
    if(argc!=3)throw std::runtime_error("Usage: verify ORDER FILE");
    int n=std::stoi(argv[1]); if(n<3||n>24)throw std::runtime_error("order out of range");
    std::ifstream f(argv[2]);if(!f)throw std::runtime_error("could not read file");
    std::vector<U> tab(1u<<n,0);
    std::unordered_set<U> seen;size_t rowswithn=0;
    for(std::string row;std::getline(f,row);){
        std::istringstream s(row);U m;G g;
        if(!(s>>m>>g.n)||g.n<0||g.n>n||m&7||m>=(2u<<n)||!seen.insert(m).second)
            throw std::runtime_error("bad row or duplicate mask");
        for(std::string e;s>>e;){
            size_t dash=e.find('-'),p,q;
            if(dash==std::string::npos||dash==0||dash+1==e.size())throw std::runtime_error("bad edge token");
            int u=std::stoi(e.substr(0,dash),&p),v=std::stoi(e.substr(dash+1),&q);
            if(p!=dash||q!=e.size()-dash-1||u<0||v<0||u>=g.n||v>=g.n||u==v||(g.a[u]&(1u<<v)))
                throw std::runtime_error("bad edge in mask "+std::to_string(m));
            g.a[u]|=1u<<v;g.a[v]|=1u<<u;
        }
        U got=lengths(g,tab);
        if(m!=got)throw std::runtime_error("incorrect spectrum: claimed "+std::to_string(m)+", found "+std::to_string(got));
        rowswithn+=(m>>n)&1;
    }
    if(seen.empty())throw std::runtime_error("empty certificate");
    std::cout<<"order="<<n<<" verified="<<seen.size()<<" with_"<<n<<"_cycle="<<rowswithn<<'\n';
}
