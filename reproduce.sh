#!/usr/bin/env bash
set -euo pipefail
cd "$(dirname "$0")"
end=${1:-24}
[[ $end =~ ^(19|20|21|22|23|24)$ ]]
mkdir -p build results
if [[ ! -d upstream/.git ]]; then
    git clone https://github.com/jrusakie/erdos84-cycle-sets upstream
fi
commit=89c56565b718caa00890b8b071676b1b73431200
git -C upstream checkout --detach "$commit"
a=upstream/data/R18_programA.txt
b=upstream/data/R18_programB.txt
sha256sum -c <<'CHECKS'
ec18071658f027d1e1cf492910cc12d84ef502c361008c4791344410d5b4d87c  upstream/data/R18_programA.txt
e9665a597c05283edeb8730c4d60f47cd646c2630457402f167033eb4c16ae4c  upstream/data/R18_programB.txt
CHECKS
c++ -std=c++17 -O3 -Wall -Wextra -Wpedantic -o build/add_vertex add_vertex.cpp
c++ -std=c++17 -O3 -Wall -Wextra -Wpedantic -o build/verify verify.cpp
build/add_vertex 19 "$a" "$b" - core-uncapped > results/19-first.txt
build/add_vertex 19 "$a" "$b" results/19-first.txt all > results/19-second.txt
build/add_vertex 19 "$a" "$b" results/19-second.txt split > results/R19.txt
build/verify 19 results/R19.txt
for ((n=20;n<=end;++n)); do
    build/add_vertex "$n" "results/R$((n-1)).txt" - - core > "results/R$n.txt"
    build/verify "$n" "results/R$n.txt"
done
for ((n=19;n<=end;++n)); do
    grep "  results/R$n.txt\$" CERTIFICATES.sha256 | sha256sum -c
done
