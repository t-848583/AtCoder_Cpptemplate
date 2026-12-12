#pragma once
#include <bits/stdc++.h>

// CppShelf 1.3.0 ・ 競技プログラミング用 C++20 以降（GCC）

// 同じ値が何回出るか数える
// a は配列または文字列
// 戻り値：値をキー、回数を値とする map
// 異なる値を K 種とすると O(N log(K+1))。未登録のキーを [] で読むと 0 が追加される。
template<class Range>
auto frequencies(const Range& a) {
    std::map<typename Range::value_type, int> cnt;
    // 未登録の値は 0 回から数え始める
    for (const auto& x : a) ++cnt[x];
    return cnt;
}

// 使用例（solve 内）
/*
std::vector<int> a{4,7,4};
auto cnt = frequencies(a);
// 結果：cnt[4] = 2、cnt[7] = 1
*/

// 同じ値のペアを数える
// a はペアを探す配列
// 戻り値：i < j かつ a[i] = a[j] の組数
// 過去に見た同じ値の個数だけ加算。O(N log N)
template<class T>
long long equal_pairs(const std::vector<T>& a) {
    std::map<T, int> seen;
    long long pairs = 0;
    // 今回の要素を登録する前の出現回数だけペアが増える
    for (auto x : a) pairs += seen[x]++;
    return pairs;
}

// 使用例（solve 内）
/*
std::vector<int> a{2,2,5,2};
auto n = equal_pairs(a);
// 結果：n = 3
*/

// 重複を除いて小さい順に並べる
// a は重複を取り除く配列
// 戻り値：異なる値だけの昇順配列
// 元の配列を保持。O(N log N)
template<class T>
std::vector<T> distinct_values(std::vector<T> a) {
    std::sort(a.begin(), a.end());
    // 隣り合う重複をまとめた後、不要な末尾を削る
    a.erase(std::unique(a.begin(), a.end()), a.end());
    return a;
}

// 使用例（solve 内）
/*
std::vector<int> a{5,1,5};
auto v = distinct_values(a);
// 結果：v = {1,5}
*/

// 元の番号を残して得点順に並べる
// a[i] は参加者 i の得点
// 戻り値：高得点順の添字（0 始まり）
// 同点なら元の順。1 始まりの番号は出力時に +1。O(N log N)
template<class T>
std::vector<int> score_order(const std::vector<T>& a) {
    std::vector<int> idx(a.size());
    // 得点の代わりに元の添字を並べ替える
    std::iota(idx.begin(), idx.end(), 0);
    std::sort(idx.begin(), idx.end(), [&](int i, int j) {
        if (a[i] != a[j]) return a[i] > a[j];
        return i < j;
    });
    return idx;
}

// 使用例（solve 内）
/*
std::vector<int> a{3,9,9};
auto id = score_order(a);
// 結果：id = {1,2,0}
*/

// 順列の値から位置を引く
// a は 1〜N が各1回現れる配列
// 戻り値：pos[x] は x の位置（0 始まり）
// 交換する場合は pos も同時に更新。O(N)
template<class T>
std::vector<int> positions(const std::vector<T>& a) {
    std::vector<int> pos(a.size() + 1);
    // 値から位置を引けるようにする。pos[0] は使わない
    for (int i = 0; i < int(a.size()); ++i) pos[a[i]] = i;
    return pos;
}

// 使用例（solve 内）
/*
std::vector<int> a{2,3,1};
auto pos = positions(a);
// 結果：pos[1] = 2、pos[2] = 0、pos[3] = 1
*/

// 大きな値を連番にする
// a は順位を付ける配列
// 戻り値：元の順に並べた 0 始まりの順位
// 同じ値は同順位。O(N log N)
template<class T>
std::vector<int> compress_rank(const std::vector<T>& a) {
    auto b = a;
    std::sort(b.begin(), b.end());
    // 同じ値を一つにまとめ、昇順での位置を順位に使う
    b.erase(std::unique(b.begin(), b.end()), b.end());
    std::vector<int> rank;
    for (auto x : a)
        rank.push_back(std::lower_bound(b.begin(), b.end(), x) - b.begin());
    return rank;
}

// 使用例（solve 内）
/*
std::vector<int> a{50,10,50};
auto r = compress_rank(a);
// 結果：r = {1,0,1}
*/

// グループごとの最大値を求める
// keys[i] は所属、a[i] は値。両配列は同じ長さ
// 戻り値：所属別の最大値
// 負数も可。O(N log N)
template<class K, class V>
auto group_max(const std::vector<K>& keys, const std::vector<V>& a) {
    std::map<K,V> best;
    for (size_t i = 0; i < a.size(); ++i) {
        // 初出の値で初期化し、負の値だけのグループにも対応する
        auto [it, added] = best.emplace(keys[i], a[i]);
        if (!added && it->second < a[i]) it->second = a[i];
    }
    return best;
}

// 使用例（solve 内）
/*
std::vector<int> keys{1,2,1}, a{-5,7,-2};
auto b = group_max(keys,a);
// 結果：b[1] = -2、b[2] = 7
*/

// 初めて出た値の位置だけ残す
// a は先頭から調べる配列
// 戻り値：初出の添字（0 始まり）
// 出現順を保持。比較1回が O(1) なら O(N log N)
template<class T>
auto first_indices(const std::vector<T>& a) {
    std::set<T> seen;
    std::vector<int> idx;
    for (int i = 0; i < int(a.size()); ++i)
        // 挿入が成功するのは、その値を初めて見たときだけ
        if (seen.insert(a[i]).second) idx.push_back(i);
    return idx;
}

// 使用例（solve 内）
/*
std::vector<int> a{5,5,2};
auto idx = first_indices(a);
// 結果：idx = {0,2}
*/

// 値ごとに出現位置をまとめる
// a は位置を記録する配列
// 戻り値：値ごとの添字の昇順リスト
// 添字は 0 始まり。O(N log N)
template<class T>
auto occurrences(const std::vector<T>& a) {
    std::map<T, std::vector<int>> pos;
    // 左から順に追加するので、添字は昇順に並ぶ
    for (int i = 0; i < int(a.size()); ++i)
        pos[a[i]].push_back(i);
    return pos;
}

// 使用例（solve 内）
/*
std::vector<int> a{3,1,3};
auto p = occurrences(a);
// 結果：p[3] = {0,2}
*/

// まだ現れていない最小の非負整数を探す
// a は符号付き整数の配列
// 戻り値：0 から調べた最初の欠番
// 答えは 0〜N。負数や N より大きい値は無視。O(N)
template<class T>
int mex_value(const std::vector<T>& a) {
    int n = a.size();
    // 要素が n 個なら 0〜n の中に必ず欠番がある
    std::vector<char> used(n+1);
    for (T x : a) if (0 <= x && x <= n) used[x] = 1;
    return std::find(used.begin(), used.end(), 0) - used.begin();
}

// 使用例（solve 内）
/*
std::vector<int> a{0,1,1,3,-1};
int x = mex_value(a);
// 結果：x = 2
*/

// 和が K になるペアを数える
// a は整数列、k は目標の和
// 戻り値：i < j で和が k の組数
// k − x が long long に収まる整数。O(N log N)
template<class T>
long long sum_pairs(const std::vector<T>& a, long long k) {
    std::map<long long, int> seen;
    long long ans = 0;
    for (long long x : a) {
        // 既に見た値だけを相手にし、同じ組を二度数えない
        ans += seen[k-x];
        ++seen[x];
    }
    return ans;
}

// 使用例（solve 内）
/*
std::vector<int> a{2,2,2,3,1};
auto n = sum_pairs(a,4);
// 結果：n = 4
*/

// 区間の合計を何度も求める
// a は合計を求める数列
// 戻り値：先頭に 0 を置いた累積和 p
// [l, r) の和は p[r] − p[l]。和は long long の範囲内。構築 O(N)
template<class T>
// p[i] は先頭 i 個の合計。p[0] は 0
std::vector<long long> prefix_sum(const std::vector<T>& a) {
    std::vector<long long> p(a.size() + 1);
    for (size_t i = 0; i < a.size(); ++i) p[i+1] = p[i] + a[i];
    return p;
}

// 使用例（solve 内）
/*
std::vector<int> a{3,5,7,2};
auto p = prefix_sum(a);
// 結果：p = {0,3,8,15,17}
*/

// 区間内で隣り合う同じ文字を数える
// s は隣り合う文字を比較する文字列
// 戻り値：先頭から各位置までの一致回数 p
// 1 始まりの閉区間 [l,r] では p[r] − p[l]。作成 O(N)、質問 O(1)
std::vector<int> adjacent_counts(const std::string& s) {
    std::vector<int> p(s.size() + 1);
    // 先頭 i+1 文字に含まれる等しい隣接ペアを数える
    for (size_t i = 1; i < s.size(); ++i)
        p[i+1] = p[i] + (s[i] == s[i-1]);
    return p;
}

// 使用例（solve 内）
/*
std::string s = "aaabb";
auto p = adjacent_counts(s);
// 結果：p[5] - p[2] = 2
*/

// 長さ K の連続区間で和を最大にする
// a は整数列、k は固定する区間の長さ
// 戻り値：最大の区間和
// 1 ≤ k ≤ N。和と更新途中の値が long long に収まる整数。O(N)
template<class T>
long long max_window(const std::vector<T>& a, int k) {
    long long sum = std::accumulate(a.begin(), a.begin()+k, 0LL);
    long long best = sum;
    for (int i = k; i < int(a.size()); ++i) {
        // 左端を引き、次の右端を加えて区間を一つずらす
        sum -= a[i-k];
        sum += a[i];
        best = std::max(best, sum);
    }
    return best;
}

// 使用例（solve 内）
/*
std::vector<int> a{-3,-2,-1};
auto best = max_window(a,2);
// 結果：best = -3
*/

// 和が上限以下の最長区間を探す
// a は非負整数列、k は和の上限
// 戻り値：最大の長さ
// 負の要素があると使えない。k ≥ 0、和は long long の範囲内。O(N)
template<class T>
int longest_bounded(const std::vector<T>& a, long long k) {
    long long sum = 0;
    int l = 0, best = 0;
    for (int r = 0; r < int(a.size()); ++r) {
        sum += a[r];
        // 和が上限に戻るまで左端を進める
        while (sum > k) sum -= a[l++];
        best = std::max(best, r-l+1);
    }
    return best;
}

// 使用例（solve 内）
/*
std::vector<int> a{9,2,0,3};
auto len = longest_bounded(a,5);
// 結果：len = 3
*/

// 複数の区間にまとめて足す
// n は配列の長さ、ops は (左端, 右端の次, 加算値) の一覧
// 戻り値：最終値
// 初期値 0。0 ≤ l ≤ r ≤ n。途中の差分・和は long long。O(N+Q)
auto range_add(int n, const std::vector<std::tuple<int,int,long long>>& ops) {
    std::vector<long long> d(n+1);
    for (auto [l,r,x] : ops) {
        // 区間の開始で加算し、終了直後に打ち消す
        d[l] += x;
        d[r] -= x;
    }
    d.pop_back();
    std::partial_sum(d.begin(), d.end(), d.begin());
    return d;
}

// 使用例（solve 内）
/*
int n = 4;
auto v = range_add(n, {{0,3,2},{2,4,1}});
// 結果：v = {2,2,3,1}
*/

// 和が K の連続区間を数える
// a は整数列、k は目標の和
// 戻り値：和が k の空でない区間数
// 負数も可。累積和とその差は long long。O(N log N)
template<class T>
long long count_ranges(const std::vector<T>& a, long long k) {
    // 先頭から始まる区間も数えるため、空の累積和 0 を1件登録する
    std::map<long long,int> freq{{0,1}};
    long long sum = 0, count = 0;
    for (auto x : a) {
        sum += x;
        count += freq[sum-k];
        ++freq[sum];
    }
    return count;
}

// 使用例（solve 内）
/*
std::vector<int> a{1,-1,1};
auto n = count_ranges(a,1);
// 結果：n = 3
*/

// 重なる区間をまとめる
// a は半開区間 [l,r) の一覧
// 戻り値：重なりのない区間列
// 接する区間も連結。空区間は無視。O(N log N)
using Interval = std::pair<long long,long long>;
auto merge_ranges(std::vector<Interval> a) {
    // 左端の順に処理すると、最後の区間との比較だけでよい
    std::sort(a.begin(), a.end());
    std::vector<Interval> out;
    for (auto [l,r] : a) {
        if (l >= r) continue;
        if (out.empty() || out.back().second < l)
            out.emplace_back(l,r);
        else out.back().second = std::max(out.back().second, r);
    }
    return out;
}

// 使用例（solve 内）
/*
std::vector<Interval> a{{3,6},{1,4},{8,9}};
auto v = merge_ranges(a);
// 結果：v = {{1,6},{8,9}}
*/

// 周期を繰り返した後の位置を求める
// a は各区間の長さ、t は経過時間
// 戻り値：区間の添字と開始からの経過時間
// 0 始まり。正の長さが1個以上、合計は long long、t ≥ 0。O(N)
template<class T>
auto cycle_at(const std::vector<T>& a, long long t) {
    // 何周しても位置は同じなので、1周分の余りだけ使う
    t %= std::accumulate(a.begin(), a.end(), 0LL);
    int i = 0;
    while (t >= a[i]) t -= a[i++];
    return std::pair{i,t};
}

// 使用例（solve 内）
/*
std::vector<int> a{3,5,2};
auto [i,t] = cycle_at(a,14);
// 結果：i = 1、t = 1
*/

// 同じ文字の連続をまとめる
// s は連続する文字をまとめる文字列
// 戻り値：文字と連続回数の組
// 離れて現れた同じ文字は別々に数える。O(N)
auto runs(const std::string& s) {
    std::vector<std::pair<char, int>> out;
    for (char c : s) {
        // 文字が変わったら新しい区間を始める
        if (out.empty() || out.back().first != c)
            out.emplace_back(c, 0);
        ++out.back().second;
    }
    return out;
}

// 使用例（solve 内）
/*
std::string s = "aaabba";
auto r = runs(s);
// 結果：r = {{'a',3},{'b',2},{'a',1}}
*/

// 区間が回文か判定する
// s は文字列、l は左端、r は右端の次
// 戻り値：回文なら true
// 0 始まりの半開区間 [l,r)。空でも真。O(r−l)
bool palindrome(const std::string& s, int l, int r) {
    // 両端の文字を比較しながら内側へ進む
    while (l < r) {
        if (s[l++] != s[--r]) return false;
    }
    return true;
}

// 使用例（solve 内）
/*
std::string s = "xabbay";
bool ok = palindrome(s,1,5);
// 結果：ok = true
*/

// 区切り文字で分割する
// s は分割する文字列、sep は区切り文字
// 戻り値：部分文字列の配列
// 連続する区切りや末尾の空要素も保持。O(N)
auto split_by(const std::string& s, char sep) {
    std::vector<std::string> out(1);
    for (char c : s) {
        // 区切りが来るたびに次の空要素を用意する
        if (c == sep) out.emplace_back();
        else out.back() += c;
    }
    return out;
}

// 使用例（solve 内）
/*
std::string s = "a,,b,";
auto v = split_by(s,',');
// 結果：v = {"a","","b",""}
*/

// 部分文字列が現れる位置をすべて探す
// s は検索対象、t は探す文字列
// 戻り値：開始位置の配列
// 0 始まり。重なりを含む。最悪 O(NM)
auto match_starts(const std::string& s, const std::string& t) {
    std::vector<int> pos;
    // 一致した後も1文字ずつ進め、重なった出現を拾う
    for (size_t i = 0; i+t.size() <= s.size(); ++i)
        if (s.compare(i,t.size(),t) == 0) pos.push_back(i);
    return pos;
}

// 使用例（solve 内）
/*
std::string s = "aaaa", t = "aa";
auto v = match_starts(s,t);
// 結果：v = {0,1,2}
*/

// 順番を保って文字を抜き出せるか調べる
// s は元の文字列、t は取り出したい文字列
// 戻り値：可能なら true
// 連続する必要はない。空の t も可。O(N)
bool is_subsequence(const std::string& s, const std::string& t) {
    size_t j = 0;
    for (char c : s)
        // 次に必要な文字と一致したときだけ t の位置を進める
        if (j < t.size() && c == t[j]) ++j;
    return j == t.size();
}

// 使用例（solve 内）
/*
std::string s = "abcde", t = "ace";
bool ok = is_subsequence(s,t);
// 結果：ok = true
*/

// 異なる文字の位置を列挙する
// s と t は同じ長さの文字列
// 戻り値：異なる位置の配列
// 0 始まり。個数は返り値の size()。O(N)
auto mismatches(const std::string& s, const std::string& t) {
    std::vector<int> pos;
    // 一致しなかった位置だけを残す
    for (int i = 0; i < int(s.size()); ++i)
        if (s[i] != t[i]) pos.push_back(i);
    return pos;
}

// 使用例（solve 内）
/*
std::string s = "abc", t = "adc";
auto v = mismatches(s,t);
// 結果：v = {1}
*/

// 英小文字の一括置換をまとめて処理する
// s は英小文字列、ops は (置換元, 置換先) の一覧
// 戻り値：順に全置換した文字列
// 置換元・先とも a〜z。O(N+26Q)
std::string replace_letters(std::string s,
        const std::vector<std::pair<char,char>>& ops) {
    std::string f = "abcdefghijklmnopqrstuvwxyz";
    // 元の各文字が最終的に何になるかを26文字の表で管理する
    for (auto [from,to] : ops)
        std::replace(f.begin(), f.end(), from, to);
    for (char& c : s) c = f[c-'a'];
    return s;
}

// 使用例（solve 内）
/*
std::string s = "abc";
auto v = replace_letters(s, {{'a','b'},{'b','c'}});
// 結果：v = "ccc"
*/

// 並べ方を重複なく全探索する
// a は並べ替える列、ok は各並びを受け取る判定関数
// 戻り値：条件を満たす並べ方の数
// N が小さいとき。最悪 O(N! × (N + 判定時間))。個数は long long の範囲内。
template<class Range, class F>
long long count_orders(Range a, F ok) {
    // 辞書順の先頭から始めると同じ並びを重複して数えない
    std::sort(a.begin(), a.end());
    long long count = 0;
    do {
        if (ok(a)) ++count;
    } while (std::next_permutation(a.begin(), a.end()));
    return count;
}

// 使用例（solve 内）
/*
std::string s = "aba";
auto ok = [](const auto& a){ return a.front() == 'a'; };
auto n = count_orders(s,ok);
// 結果：n = 2
*/

// 選ぶ・選ばないを全探索する
// a は整数列、target は目標の和
// 戻り値：和が一致する選び方の数
// 空集合を含む。値が同じでも位置が違えば別。N は 20 程度まで。O(N × 2^N)
template<class T>
long long subset_count(const std::vector<T>& a, long long target) {
    long long count = 0;
    // mask の i ビット目が 1 なら a[i] を選ぶ
    for (long long mask = 0; mask < (1LL << a.size()); ++mask) {
        long long sum = 0;
        for (size_t i = 0; i < a.size(); ++i)
            if ((mask >> i) & 1) sum += a[i];
        if (sum == target) ++count;
    }
    return count;
}

// 使用例（solve 内）
/*
std::vector<int> a{1,1,2};
auto n = subset_count(a,2);
// 結果：n = 2
*/

// 各位置の上限が違う数列を全列挙する
// r[i] は位置 i の上限、visit は完成した列を受け取る関数
// 戻り値：なし。各列を順に渡す
// 各要素は 1〜r[i]。N が小さく全列挙可能なとき。1列の処理が O(N) なら O(N × 各上限の積)
template<class T, class F>
void enumerate_rows(const std::vector<T>& r, F visit) {
    std::vector<T> a(r.size());
    auto rec = [&](auto& self, size_t i) -> void {
        // 全ての位置が埋まったら現在の列を渡す。保存する場合はコピーする
        if (i == r.size()) { visit(std::as_const(a)); return; }
        for (a[i] = 1; a[i] <= r[i]; ++a[i]) self(self,i+1);
    };
    rec(rec,0);
}

// 使用例（solve 内）
/*
std::vector<int> r{2,3};
int count = 0;
enumerate_rows(r, [&](const auto& a) {
    if ((a[0]+a[1])%2 == 0) ++count;
});
// 結果：count = 3
*/

// N 個から K 個を選ぶ組を列挙する
// n は候補数、k は選ぶ数、visit は選んだ添字列を受け取る関数
// 戻り値：なし。昇順の添字列を順に渡す
// 0 ≤ k ≤ n、添字は 0 始まり。再帰の深さ k。1組 O(k) の処理で O((k+1) × nCk)
template<class F>
void choose_k(int n, int k, F visit) {
    std::vector<int> a;
    auto rec = [&](auto& self, int start, int left) -> void {
        if (!left) { visit(std::as_const(a)); return; }
        // 残りの候補が不足する位置には進まない
        for (int i = start; i <= n-left; ++i) {
            a.push_back(i);
            self(self,i+1,left-1);
            a.pop_back();
        }
    };
    rec(rec,0,k);
}

// 使用例（solve 内）
/*
int n = 5, k = 2, count = 0;
choose_k(n,k,[&](const auto& v){ ++count; });
// 結果：count = 10
*/

// 条件を満たす最小値を探す
// lo は偽、hi は真の端点。ok(x) は条件を満たすと true
// 戻り値：最初に真になる整数
// lo < hi、偽から真へ単調。端点は番兵でもよい。O(log(hi−lo))
template<class F>
long long first_true(long long lo, long long hi, F ok) {
    // 偽と真の境界を挟んだまま、端点が隣り合うまで絞る
    while (lo + 1 < hi) {
        auto m = std::midpoint(lo, hi);
        if (ok(m)) hi = m;
        else lo = m;
    }
    return hi;
}

// 使用例（solve 内）
/*
auto ok = [](long long n){ return n*n >= 30; };
auto x = first_true(0, 10, ok);
// 結果：x = 6
*/

// 条件を満たす最大値を探す
// lo は真、hi は偽の端点。ok(x) は条件を満たすと true
// 戻り値：最後に真になる整数
// lo < hi、真から偽へ単調。O(log(hi−lo))
template<class F>
long long last_true(long long lo, long long hi, F ok) {
    // 条件を満たす側の端点 lo を答えとして残す
    while (lo + 1 < hi) {
        auto m = std::midpoint(lo, hi);
        if (ok(m)) lo = m;
        else hi = m;
    }
    return lo;
}

// 使用例（solve 内）
/*
auto ok = [](long long n){ return n*n <= 30; };
auto x = last_true(0, 10, ok);
// 結果：x = 5
*/

// 昇順の配列で同じ値の範囲を探す
// a は昇順配列、x は探す値
// 戻り値：x の範囲 [l, r)
// 存在しないとき l = r。O(log N)
template<class T, class U>
auto equal_span(const std::vector<T>& a, U x) {
    // x 以上の先頭と x より大きい値の先頭を得る
    auto [l, r] = std::equal_range(a.begin(), a.end(), x);
    return std::pair{l - a.begin(), r - a.begin()};
}

// 使用例（solve 内）
/*
std::vector<int> a{1,2,2,4};
auto [l,r] = equal_span(a,2);
// 結果：l = 1、r = 3
*/

// 指定範囲の値が何個あるか数える
// a は昇順配列、l は下限、r は上限（両端を含む）
// 戻り値：l ≤ x ≤ r の個数
// 重複を含む。ソート済みなら1回 O(log N)
template<class T, class L, class R>
long long in_range(const std::vector<T>& a, L l, R r) {
    if (r < l) return 0;
    // 下限以上の先頭から上限を超える直前までを数える
    auto first = std::lower_bound(a.begin(), a.end(), l);
    auto last = std::upper_bound(a.begin(), a.end(), r);
    return last-first;
}

// 使用例（solve 内）
/*
std::vector<int> a{1,2,2,4};
auto n = in_range(a,2,4);
// 結果：n = 3
*/

// 指定した値に最も近い値を探す
// a は空でない昇順配列、x は基準値
// 戻り値：最も近い値
// 空でない配列。値は long long に収まること。同距離なら小さい方。O(log N)
template<class T>
long long closest_value(const std::vector<T>& a, long long x) {
    auto it = std::lower_bound(a.begin(), a.end(), x);
    if (it == a.end()) return a.back();
    if (it == a.begin()) return *it;
    long long l = *std::prev(it), r = *it;
    // 左右の中点で比較すると、差のあふれを防げる
    return x <= std::midpoint(l,r) ? l : r;
}

// 使用例（solve 内）
/*
std::vector<int> a{1,4,8};
auto x = closest_value(a,6);
// 結果：x = 4
*/

// つながったマスの塊を数える
// a は盤面、cell は対象文字（既定は #）。
// 第3引数 diagonal は true で斜めを含む8方向、false で上下左右の4方向（既定）
// 戻り値：塊の数
// 初期設定は # を上下左右の 4 方向で探索。盤面をコピーして処理。O(HW)
int islands(std::vector<std::string> a, char cell = '#',
            bool diagonal = false) {
    int h = a.size(), w = h ? a[0].size() : 0, count = 0;
    std::queue<std::pair<int,int>> q;
    auto visit = [&](int r, int c) {
        if (r < 0 || c < 0 || r >= h || c >= w) return;
        if (a[r][c] != cell) return;
        // 訪問済みのマスを別の文字に変え、二重登録を防ぐ
        a[r][c] = cell == '#' ? '.' : '#';
        q.emplace(r, c);
    };
    for (int i = 0; i < h; ++i) for (int j = 0; j < w; ++j) {
        if (a[i][j] != cell) continue;
        ++count;
        visit(i, j);
        while (!q.empty()) {
            auto [r, c] = q.front();
            q.pop();
            for (int x = -1; x <= 1; ++x)
                for (int y = -1; y <= 1; ++y)
                    if (diagonal || x == 0 || y == 0)
                        visit(r+x, c+y);
        }
    }
    return count;
}

// 使用例（solve 内）
/*
std::vector<std::string> a{"#.",".#"};
int n = islands(a,'#',false);
// 結果：n = 2
int m = islands(a,'#',true);
// 結果：m = 1（斜めにつながる）
*/

// 壁を避けて最短手数を求める
// a は盤面、sr は開始行、sc は開始列
// 戻り値：各マスへの最短距離
// 0 始まり。上下左右に 1 歩ずつ進む。壁 # と未到達は −1。O(HW)
auto grid_bfs(const std::vector<std::string>& a, int sr, int sc) {
    int h = a.size(), w = h ? a[0].size() : 0;
    std::vector d(h, std::vector<int>(w, -1));
    std::queue<std::pair<int,int>> q;
    auto visit = [&](int r, int c, int dist) {
        if (r < 0 || c < 0 || r >= h || c >= w) return;
        // 壁と到達済みのマスは通過しない
        if (a[r][c] == '#' || d[r][c] != -1) return;
        d[r][c] = dist;
        q.emplace(r, c);
    };
    visit(sr, sc, 0);
    while (!q.empty()) {
        auto [r, c] = q.front();
        q.pop();
        visit(r+1, c, d[r][c]+1);
        visit(r-1, c, d[r][c]+1);
        visit(r, c+1, d[r][c]+1);
        visit(r, c-1, d[r][c]+1);
    }
    return d;
}

// 使用例（solve 内）
/*
std::vector<std::string> a{".#.","..."};
auto d = grid_bfs(a,0,0);
// 結果：d = {{0,-1,4},{1,2,3}}
*/

// マス目を時計回りに90度回転する
// a は回転前の文字列の配列
// 戻り値：回転後の盤面
// H 行 W 列が W 行 H 列になる。O(HW)
auto rotate_right(const std::vector<std::string>& a) {
    int h = a.size(), w = h ? a[0].size() : 0;
    std::vector<std::string> b(w, std::string(h, ' '));
    for (int i = 0; i < h; ++i)
        for (int j = 0; j < w; ++j)
            // 元の行を右から数えた列に変換する
            b[j][h-1-i] = a[i][j];
    return b;
}

// 使用例（solve 内）
/*
std::vector<std::string> a{"abc","def"};
auto b = rotate_right(a);
// 結果：b = {"da","eb","fc"}
*/

// 長方形の合計を何度も求める
// a は長方形の数値配列。sum(t,l,b,r) は行 [t,b)、列 [l,r) を指定
// 操作結果：sum(上,左,下の次,右の次) で合計
// 0 始まり。途中の和は long long。構築 O(HW)、質問 O(1)
struct RectSum {
    std::vector<std::vector<long long>> p;
    template<class T>
    explicit RectSum(const std::vector<std::vector<T>>& a) {
        int h = a.size(), w = h ? a[0].size() : 0;
        p.assign(h+1, std::vector<long long>(w+1));
        for (int i=0; i<h; ++i) for (int j=0; j<w; ++j)
            p[i+1][j+1] = p[i][j+1]+p[i+1][j]-p[i][j]+a[i][j];
    }
    long long sum(int t, int l, int b, int r) const {
        // 上側と左側を除き、二重に引いた左上を戻す
        return p[b][r]-p[t][r]-p[b][l]+p[t][l];
    }
};

// 使用例（solve 内）
/*
std::vector<std::vector<int>> a{{1,2},{3,4}};
RectSum p(a);
auto x = p.sum(0,1,2,2);
// 結果：x = 6
*/

// 指定文字を囲む最小の長方形を求める
// a は盤面、c は囲む対象の文字
// 戻り値：上・左・下・右の端
// 端を含む 0 始まり。該当なしは全て −1。O(HW)
auto bounds_of(const std::vector<std::string>& a, char c) {
    int top = -1, left = -1, bottom = -1, right = -1;
    for (int i=0; i<int(a.size()); ++i)
        for (int j=0; j<int(a[i].size()); ++j) if (a[i][j]==c) {
            // 上から走査するので、最初の一致が上端になる
            if (top < 0) top = i;
            if (left < 0 || j < left) left = j;
            bottom = i;
            right = std::max(right,j);
        }
    return std::tuple{top,left,bottom,right};
}

// 使用例（solve 内）
/*
std::vector<std::string> a{"..#",".#."};
auto [t,l,b,r] = bounds_of(a,'#');
// 結果：t = 0、l = 1、b = 1、r = 2
*/

// 盤面から小さい模様を探す
// a は検索する盤面、b は探す模様
// 戻り値：一致した左上の行と列の一覧
// どちらも空でない長方形。0 始まり。回転なし。O(HW × 模様の面積)
auto find_pattern(const std::vector<std::string>& a,
                  const std::vector<std::string>& b) {
    std::vector<std::pair<int,int>> hits;
    for (size_t i=0; i+b.size()<=a.size(); ++i)
        for (size_t j=0; j+b[0].size()<=a[0].size(); ++j) {
            size_t k = 0;
            // 模様の各行を、候補の左上を基準に順に比較する
            while (k<b.size() && a[i+k].compare(j,b[k].size(),b[k])==0)
                ++k;
            if (k==b.size()) hits.emplace_back(i,j);
        }
    return hits;
}

// 使用例（solve 内）
/*
std::vector<std::string> a{"abc","def"}, b{"bc","ef"};
auto v = find_pattern(a,b);
// 結果：v = {{0,1}}
*/

// 辺の一覧から隣接リストを作る
// n：頂点数。u[i]：始点、v[i]：終点
// 第4引数 directed：true で有向、false で無向（省略時は false）
// 戻り値：g[i] は入力の頂点 i+1 から移動できる頂点の一覧（0 始まり）
// 入力は 1〜n、戻り値は 0 始まり。u と v は同じ長さ。O(V+E)
template<class T>
auto make_graph(int n, const std::vector<T>& u,
                const std::vector<T>& v, bool directed = false) {
    std::vector<std::vector<int>> g(n);
    for (size_t i = 0; i < u.size(); ++i) {
        // 入力の頂点番号を 0 始まりに変換する
        int a = u[i]-1, b = v[i]-1;
        g[a].push_back(b);
        // 無向のときだけ逆方向の辺も登録する
        if (!directed) g[b].push_back(a);
    }
    return g;
}

// 使用例（solve 内）
/*
int n = 3;
std::vector<int> u{1,1,2}, v{2,3,3};
// 第4引数 directed = true（有向）
auto g = make_graph(n,u,v,true);
// 結果：g = {{1,2},{2},{}}

// directed = false（無向）。第4引数を省略しても同じ
auto h = make_graph(n,u,v,false);
// 結果：h = {{1,2},{0,2},{0,1}}
*/

// つながった頂点のグループ数を数える
// g は無向グラフの隣接リスト
// 戻り値：連結成分数
// 頂点は 0 始まり。孤立した頂点も 1 個と数える。O(V+E)
int components(const std::vector<std::vector<int>>& g) {
    std::vector<char> seen(g.size());
    int count = 0;
    for (int s = 0; s < int(g.size()); ++s) {
        if (seen[s]) continue;
        // まだ訪れていない頂点から探索するたびに成分が一つ増える
        ++count;
        std::vector<int> st{s};
        seen[s] = true;
        while (!st.empty()) {
            int v = st.back();
            st.pop_back();
            for (int u : g[v]) {
                if (seen[u]) continue;
                seen[u] = true;
                st.push_back(u);
            }
        }
    }
    return count;
}

// 使用例（solve 内）
/*
std::vector<std::vector<int>> g{{1},{0},{}};
int count = components(g);
// 結果：count = 2
*/

// 最短の辺数を求める（BFS）
// g[v] は頂点 v からの移動先。s は始点
// 戻り値：各頂点までの辺数
// 重みなし。頂点は 0 始まり、未到達は −1。O(V+E)
std::vector<int> bfs(const std::vector<std::vector<int>>& g, int s) {
    std::vector<int> dist(g.size(), -1);
    // 先に見つけた頂点から順に調べると初訪問時に最短距離が決まる
    std::queue<int> q;
    q.push(s);
    dist[s] = 0;
    while (!q.empty()) {
        int v = q.front();
        q.pop();
        for (int u : g[v]) {
            if (dist[u] != -1) continue;
            dist[u] = dist[v] + 1;
            q.push(u);
        }
    }
    return dist;
}

// 使用例（solve 内）
/*
std::vector<std::vector<int>> g{{1},{2},{},{}};
auto d = bfs(g,0);
// 結果：d = {0,1,2,-1}
*/

// 到達できる頂点をたどる（DFS）
// g[v] は頂点 v からの移動先。s は始点
// 戻り値：訪問順
// 頂点は 0 始まり。隣接順に探索。O(V+E)
std::vector<int> dfs(const std::vector<std::vector<int>>& g, int s) {
    std::vector<char> seen(g.size());
    std::vector<int> order, st{s};
    while (!st.empty()) {
        int v = st.back();
        st.pop_back();
        if (seen[v]) continue;
        seen[v] = true;
        order.push_back(v);
        // 末尾から積むと、元の隣接リストの順で取り出せる
        for (auto it = g[v].rbegin(); it != g[v].rend(); ++it)
            if (!seen[*it]) st.push_back(*it);
    }
    return order;
}

// 使用例（solve 内）
/*
std::vector<std::vector<int>> g{{1,2},{},{}};
auto order = dfs(g,0);
// 結果：order = {0,1,2}
*/

// 重み付きの最短距離を求める
// g[v] は (移動先, 重み) の列。s は始点
// 戻り値：最短距離
// 非負重み、0 始まり。距離は LLONG_MAX 未満。未到達は LLONG_MAX。O(V+E log(E+2))
std::vector<long long> dijkstra(
    const std::vector<std::vector<std::pair<int, long long>>>& g, int s) {
    using P = std::pair<long long, int>;
    std::priority_queue<P, std::vector<P>, std::greater<P>> q;
    std::vector<long long> dist(g.size(), LLONG_MAX);
    dist[s] = 0;
    q.emplace(0, s);
    while (!q.empty()) {
        auto [d, v] = q.top();
        q.pop();
        // より短い経路が確定した後に残った古い候補を飛ばす
        if (d != dist[v]) continue;
        for (auto [u, w] : g[v]) {
            if (w >= dist[u] - d) continue;
            dist[u] = d + w;
            q.emplace(dist[u], u);
        }
    }
    return dist;
}

// 使用例（solve 内）
/*
std::vector<std::vector<std::pair<int,long long>>> g{
    {{1,5},{2,1}}, {}, {{1,2}}
};
auto d = dijkstra(g,0);
// 結果：d = {0,3,1}
*/

// 辺を追加しながら連結か調べる
// n は頂点数。join(a,b) は2頂点の集合を結合し、root(x) は代表を返す
// 操作結果：新たに結合したら真。root で代表を取得
// 0 始まりの無向グラフ。辺の削除は不可。初期化 O(N)、各操作は償却 O(α(N))
struct Groups {
    std::vector<int> p;
    explicit Groups(int n) : p(n,-1) {}
    int root(int x) {
        return p[x]<0 ? x : p[x]=root(p[x]);
    }
    bool join(int a,int b) {
        a=root(a); b=root(b);
        if (a==b) return false;
        // 根には集合サイズの負数を保存し、小さい集合を大きい集合に付ける
        if (p[a]>p[b]) std::swap(a,b);
        p[a]+=p[b];
        p[b]=a;
        return true;
    }
};

// 使用例（solve 内）
/*
Groups g(4);
g.join(1,2); g.join(2,3);
bool same = g.root(1) == g.root(3);
// 結果：same = true
*/

// 同じ移動を K 回繰り返した行き先を求める
// to[v] は頂点 v の移動先、s は始点、k は移動回数
// 戻り値：到達頂点
// 頂点ごとに行き先は 1 個。0 始まり、k ≥ 0。O(N)
template<class T>
int jump_to(const std::vector<T>& to, int s, long long k) {
    std::vector<int> first(to.size(),-1), path;
    while (first[s]<0) {
        first[s]=path.size();
        path.push_back(s);
        s=to[s];
    }
    // 再訪した頂点から先は同じ周期を繰り返す
    int start=first[s], len=int(path.size())-start;
    if (k<int(path.size())) return path[k];
    return path[start+(k-start)%len];
}

// 使用例（solve 内）
/*
std::vector<int> to{1,2,3,2};
int v = jump_to(to,0,6);
// 結果：v = 2
*/

// 整数を素因数分解する
// n は分解する正整数
// 戻り値：素因数と指数の組を昇順に列挙
// 1 なら空。試し割り O(√n)
std::vector<std::pair<long long, int>> factorize(long long n) {
    std::vector<std::pair<long long, int>> res;
    // p*p の代わりに n/p と比較して積のあふれを防ぐ
    for (long long p = 2; p <= n / p; ++p) {
        if (n % p) continue;
        int e = 0;
        while (n % p == 0) n /= p, ++e;
        res.emplace_back(p, e);
    }
    if (n > 1) res.emplace_back(n, 1);
    return res;
}

// 使用例（solve 内）
/*
long long n = 12;
auto f = factorize(n);
// 結果：f = {{2,2},{3,1}}
*/

// 正の約数を小さい順に列挙する
// n は正整数
// 戻り値：昇順の約数列
// 平方数の中央の約数は一度だけ。O(√n)
auto divisors(long long n) {
    std::vector<long long> low, high;
    for (long long i=1; i<=n/i; ++i) if (n%i==0) {
        low.push_back(i);
        // 平方根ちょうどの約数を二重に入れない
        if (i!=n/i) high.push_back(n/i);
    }
    low.insert(low.end(),high.rbegin(),high.rend());
    return low;
}

// 使用例（solve 内）
/*
long long n = 12;
auto d = divisors(n);
// 結果：d = {1,2,3,4,6,12}
*/

// 指定した上限までの素数を判定する
// n は判定する最大の整数
// 戻り値：i が素数なら prime[i] が真
// n ≥ 0。メモリ O(N)、時間 O(N log log N)
auto prime_table(int n) {
    std::vector<bool> prime(size_t(n)+1, true);
    prime[0] = false;
    if (n >= 1) prime[1] = false;
    for (long long p=2; p*p<=n; ++p) if (prime[p])
        // p の倍数のうち p² 未満は、より小さな素数で処理済み
        for (long long j=p*p; j<=n; j+=p) prime[j]=false;
    return prime;
}

// 使用例（solve 内）
/*
int n = 9;
auto prime = prime_table(n);
// 結果：prime[7] = true、prime[9] = false
*/

// 整数を好きな進数の桁に分ける
// n は非負整数、b は変換先の基数
// 戻り値：上位桁から並べた配列
// b ≥ 2。0 は {0}。O(桁数)
auto digits_of(long long n, int b) {
    std::vector<int> d;
    do {
        // 余りとして一番下の桁から取り出す
        d.push_back(n%b);
        n /= b;
    } while (n);
    std::reverse(d.begin(),d.end());
    return d;
}

// 使用例（solve 内）
/*
long long n = 27;
auto d = digits_of(n,5);
// 結果：d = {1,0,2}
*/

// 整数の平方根を切り捨てる
// n は非負整数
// 戻り値：x² ≤ n の最大の整数 x
// long long の範囲で積のオーバーフローを避ける。O(log(n+2))
long long floor_sqrt(long long n) {
    if (n <= 1) return n;
    long long l=1, r=n;
    while (r-l>1) {
        long long m=std::midpoint(l,r);
        // m² ≤ n を割り算で判定し、積のあふれを避ける
        if (m<=n/m) l=m;
        else r=m;
    }
    return l;
}

// 使用例（solve 内）
/*
long long n = 15;
auto x = floor_sqrt(n);
// 結果：x = 3
*/

// 割り算の結果を切り上げる
// a は割られる整数、b は正の除数
// 戻り値：a/b 以上の最小整数
// 負の a にも対応。a+b−1 を作らない。O(1)
long long ceil_div(long long a, long long b) {
    // 整数除算は 0 方向に丸めるため、余りが正のときだけ 1 足す
    return a/b + (a%b > 0);
}

// 使用例（solve 内）
/*
int a = 7, b = 3;
auto x = ceil_div(a,b);
// 結果：x = 3
*/

// 大きな累乗の余りを求める
// a は底、e は指数、m は法
// 戻り値：a の e 乗を m で割った余り
// e ≥ 0、1 ≤ m ≤ 3000000000。0 の 0 乗は 1。O(log(e+2))
long long power_mod(long long a, long long e, long long m) {
    a = (a%m + m)%m;
    long long ans = 1%m;
    while (e) {
        // 指数の最下位ビットが立っているときだけ現在の累乗を掛ける
        if (e&1) ans = ans*a%m;
        a = a*a%m;
        e >>= 1;
    }
    return ans;
}

// 使用例（solve 内）
/*
int a = -2, e = 5, m = 7;
auto x = power_mod(a,e,m);
// 結果：x = 3
*/

// 先頭を削除しながら各要素の開始位置を求める
// push(len) で長さ len を追加、pop() で先頭を削除、start(i) で位置を取得
// 操作結果：i 番目の左端
// 0 始まり。空の列で削除しない。追加した長さの総和は long long。各 O(1)
struct LengthQueue {
    std::deque<long long> p{0};
    void push(long long len) { p.push_back(p.back()+len); }
    void pop() { p.pop_front(); }
    // 現在の先頭の累積長を引き、そこを原点にする
    long long start(int i) const { return p[i]-p.front(); }
};

// 使用例（solve 内）
/*
LengthQueue q;
q.push(3); q.push(5); q.push(2);
q.pop();
auto x = q.start(1);
// 結果：x = 5
*/

// 末尾の同じ値を繰り返しまとめる
// a は左から順番に追加する整数列
// 戻り値：末尾の x,x を x+1 に統合した列
// 左から 1 個ずつ追加。統合後の値は元の型に収まること。全体 O(N)
template<class T>
auto merge_tail(const std::vector<T>& a) {
    std::vector<T> st;
    for (auto x : a) {
        // 統合した値がさらに左の値と一致すれば続けてまとめる
        while (!st.empty() && st.back()==x) {
            st.pop_back();
            ++x;
        }
        st.push_back(x);
    }
    return st;
}

// 使用例（solve 内）
/*
std::vector<int> a{2,1,1};
auto v = merge_tail(a);
// 結果：v = {3}
*/

// 重複を許して追加・1個削除・最大最小を求める
// add(x) で追加、remove_one(x) で1個削除、lo() と hi() で最小値と最大値を取得
// 操作結果：挿入、削除成否、両端の値
// 空のときは lo と hi を呼ばない。追加・削除 O(log N)、両端取得 O(1)
struct NumberBag {
    std::multiset<long long> s;
    void add(long long x) { s.insert(x); }
    bool remove_one(long long x) {
        auto it = s.find(x);
        if (it == s.end()) return false;
        // 同じ値を全て消さないよう、位置を指定して一つだけ削除する
        s.erase(it);
        return true;
    }
    long long lo() const { return *s.begin(); }
    long long hi() const { return *s.rbegin(); }
};

// 使用例（solve 内）
/*
NumberBag bag;
bag.add(2); bag.add(2); bag.add(7);
bag.remove_one(2);
// 結果：bag.lo() = 2、bag.hi() = 7
*/

// 増加する部分列の最大長を求める
// a は元の数列
// 戻り値：狭義単調増加部分列の最大長
// 同値を許す場合は upper_bound に変更。O(N log N)
template<class T>
int lis_length(const std::vector<T>& a) {
    std::vector<T> tail;
    for (auto x : a) {
        // 長さごとに末尾をできるだけ小さく保つ
        auto it = std::lower_bound(tail.begin(), tail.end(), x);
        if (it == tail.end()) tail.push_back(x);
        else *it = x;
    }
    return int(tail.size());
}

// 使用例（solve 内）
/*
std::vector<int> a{1,3,2,2,4};
auto len = lis_length(a);
// 結果：len = 3
*/

// 一部を選んで目標の和を作れるか調べる
// a は非負整数列、k は目標の和
// 戻り値：作れるなら真
// 各要素は高々 1 回。k ≥ 0。時間 O(N(K+1))、空間 O(K+1)
template<class T>
bool possible_sum(const std::vector<T>& a, int k) {
    std::vector<char> ok(k+1);
    ok[0]=1;
    // 和を大きい順に更新し、同じ要素を2回使わない
    for (long long x : a)
        for (int j=k; j>=x; --j)
            ok[j] |= ok[j-x];
    return ok[k];
}

// 使用例（solve 内）
/*
std::vector<int> a{3,4,8};
bool ok = possible_sum(a,7);
// 結果：ok = true
*/
