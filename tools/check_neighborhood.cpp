// Enumerate all 13-subsets. Count words by the exact set of incompatible incumbent words
// when that set has size 0 or 1. For one deletion, test all pairs of newly available words.
#include <bit>
#include <cstdint>
#include <iostream>
#include <string>
#include <vector>
using U=uint32_t;
int main() {
  std::vector<U> base; std::string s;
  while(std::cin>>s) {if(s.size()!=29||s.find_first_not_of("01")!=s.npos)return 2;
    U x=std::stoul(s,nullptr,2); if(std::popcount(x)!=13)return 2;
    for(U b:base)if(std::popcount(b^x)<14)return 2;
    base.push_back(x);
  }
  if(base.size()!=38)return 2;
  std::vector<std::vector<U>> one(38),two(38*38); long long total=0,zero=0,single=0,trades=0;
  for(U x=(1u<<13)-1;x<(1u<<29);) {
    int n=0,first=-1,last=-1;
    for(int j=0;j<38;++j)if(std::popcount(x&base[j])>6){++n;last=j;if(n==1)first=j;if(n==3)break;}
    if(n==0){++zero;if(zero<=2)std::cout<<"insertion "<<x<<"\n";}
    if(n==1 && x!=base[last]){one[last].push_back(x);++single;}
    if(n==2)two[first*38+last].push_back(x);
    ++total; U low=x&-x,high=x+low;x=high+(((high^x)/low)>>2);
  }
  for(int j=0;j<38;j++)for(size_t a=0;a<one[j].size();a++)for(size_t b=0;b<a;b++)
    if(std::popcount(one[j][a]^one[j][b])>=14){if(!trades)std::cout<<"trade "<<j<<" "<<one[j][a]<<" "<<one[j][b]<<"\n";++trades;}
  std::cout<<"examined "<<total<<" insertion "<<zero<<" one-conflict nonincumbents "<<single<<" compatible one-for-two "<<trades<<"\n";
  long long eligible=0,triangles=0; size_t maxpool=0;
  for(int i=0;i<38;i++)for(int j=i+1;j<38;j++){
    auto pool=two[i*38+j]; eligible+=pool.size();
    pool.insert(pool.end(),one[i].begin(),one[i].end());pool.insert(pool.end(),one[j].begin(),one[j].end());
    maxpool=std::max(maxpool,pool.size());
    for(size_t a=0;a<pool.size();a++)for(size_t b=0;b<a;b++)if(std::popcount(pool[a]^pool[b])>=14)
      for(size_t c=0;c<b;c++)if(std::popcount(pool[c]^pool[a])>=14&&std::popcount(pool[c]^pool[b])>=14){
        if(!triangles)std::cout<<"double trade "<<i<<" "<<j<<" "<<pool[a]<<" "<<pool[b]<<" "<<pool[c]<<"\n";
        ++triangles;
      }
  }
  std::cout<<"two-conflict nonincumbents "<<eligible<<" max pool "<<maxpool<<" compatible two-for-three "<<triangles<<"\n";
}
