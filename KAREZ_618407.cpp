// KAREZ-26 : Introduction to Computer Programming, Assignment 3
// Author : Muhammad Junaid Khan Nasar, CMS ID 618407
#include <iostream>
#include <iomanip>
using namespace std;

const char NAME[] = "Muhammad Junaid Khan Nasar";
const char CMSID[] = "618407";
const long long MODS = 1000000007LL;
const long long MODW = 1000003LL;
const int MAXN = 20;     // max mohallas
const int MAXM = 20;     // max tanker requests
const int MAXR = 40;     // max map rows
const int MAXC = 40;     // max map columns
const int MAXNR = 8;     // max reservoirs
const int MAXP = 28;     // max pipes
const int MAXB = 1600;   // max basins

// ===================== text helpers (own library) =====================

// Returns how many characters a text has. Input: text. Output: length.
int strLen(const char s[]) {
    int n = 0;
    while (s[n] != '\0') n++;
    return n;
}

// Compares two texts. Input: a, b. Output: 0 if equal, negative if a<b, positive if a>b.
int strCmp(const char a[], const char b[]) {
    int i = 0;
    while (a[i] != '\0' && a[i] == b[i]) i++;
    return a[i] - b[i];
}

// Copies the text src into dst. Input: src. Output: dst filled.
void strCopy(char dst[], const char src[]) {
    int i = 0;
    while (src[i] != '\0') { dst[i] = src[i]; i++; }
    dst[i] = '\0';
}

// Changes all small letters of a text to capital letters (in place).
void toUpperStr(char s[]) {
    for (int i = 0; s[i] != '\0'; i++)
        if (s[i] >= 'a' && s[i] <= 'z') s[i] = s[i] - 'a' + 'A';
}

// Cuts a line into words (separated by spaces or tabs).
// Input: line, maximum words. Output: words array filled, returns the number of words.
int splitWords(const char line[], char words[][102], int maxW) {
    int n = 0, i = 0;
    while (line[i] != '\0' && n < maxW) {
        while (line[i] == ' ' || line[i] == '\t' || line[i] == '\r') i++;
        if (line[i] == '\0') break;
        int k = 0;
        while (line[i] != '\0' && line[i] != ' ' && line[i] != '\t' && line[i] != '\r') {
            words[n][k] = line[i];
            k++; i++;
        }
        words[n][k] = '\0';
        n++;
    }
    return n;
}

// Turns a text of digits into a number. Input: text. Output: v (the number),
// returns 1 if the text is a good number (1 to 9 digits only), otherwise 0.
int textToNumber(const char s[], int& v) {
    int len = strLen(s);
    if (len == 0 || len > 9) return 0;
    v = 0;
    for (int i = 0; i < len; i++) {
        if (s[i] < '0' || s[i] > '9') return 0;
        v = v * 10 + (s[i] - '0');
    }
    return 1;
}

// ===================== random numbers and signatures =====================

// Moves the generator one step. Input: state (changed). Output: the new state value.
long long nextRandom(long long& st) {
    st = (st * 48271) % 2147483647LL;
    return st;
}

// Random whole number from lo to hi. Input: state (changed), lo, hi.
long long rnd(long long& st, long long lo, long long hi) {
    return lo + nextRandom(st) % (hi - lo + 1);
}

// Starts the generator for part p. Input: id, p. Output: state.
void startPart(long long& st, int id, int p) {
    st = (long long)id * 10 + p;
    for (int i = 0; i < 10; i++) nextRandom(st);
}

// Adds a number x to the signature s (s is changed).
void sigAdd(long long& s, long long x) {
    s = (s * 31 + x) % MODS;
}

// Absolute value of an int.
int absVal(int x) {
    return x < 0 ? -x : x;
}

// ===================== Part 0 : parameters =====================

// Computes the 13 personal parameters. Input: id. Output: p[0..12]
// (N, PCT, VAR, M, Q, R, C, SM, DIR, KW, KB, NR, K).
void computeParams(int id, int p[]) {
    p[0] = 12 + id % 7;
    p[1] = 40 + id % 31;
    p[2] = id % 2;
    p[3] = 10 + id % 6;
    p[4] = 12000 + 500 * (id % 13);
    p[5] = 12 + id % 5;
    p[6] = 16 + (id / 10) % 7;
    p[7] = 5 + (id / 100) % 3;
    p[8] = id % 8;
    p[9] = 2 + (id / 1000) % 3;
    p[10] = 3 + (id / 10000) % 4;
    p[11] = 6 + (id / 7) % 3;
    p[12] = 20 + id % 11;
}

// Part 0: prints the parameters (if show) and gives the P0 signature in sig.
void part0(int id, int show, long long& sig) {
    int p[13];
    const char lab[13][4] = {"N", "PCT", "VAR", "M", "Q", "R", "C", "SM", "DIR", "KW", "KB", "NR", "K"};
    computeParams(id, p);
    sig = 0;
    if (show) {
        cout << "===== PART 0: PERSONAL PARAMETERS =====" << endl;
        cout << "ID = " << id << endl;
    }
    for (int i = 0; i < 13; i++) {
        sigAdd(sig, p[i]);
        if (show) cout << setw(4) << lab[i] << " = " << p[i] << endl;
    }
    if (show) cout << "P0 SIGNATURE = " << sig << endl;
}

// ===================== Part 1 : people =====================

// Type number from the roll t (1=H, 2=S, 3=R, 4=F).
int typeFromRoll(int t) {
    if (t <= 8) return 1;
    if (t <= 20) return 2;
    if (t <= 40) return 4;
    return 3;
}

// Smallest size for a type.
int sizeLo(int ty) {
    switch (ty) {
        case 1: return 50;
        case 2: return 200;
        case 3: return 300;
    }
    return 5;
}

// Biggest size for a type.
int sizeHi(int ty) {
    switch (ty) {
        case 1: return 400;
        case 2: return 1500;
        case 3: return 6000;
    }
    return 60;
}

// Litres per size unit per day for a type.
int perUnit(int ty) {
    switch (ty) {
        case 1: return 120;
        case 2: return 20;
        case 3: return 75;
    }
    return 3000;
}

// Letter of a type number.
char typeChar(int ty) {
    switch (ty) {
        case 1: return 'H';
        case 2: return 'S';
        case 3: return 'R';
    }
    return 'F';
}

// Draws one code (like KD-417) from the generator. Input: state. Output: c (7 chars with end mark).
void makeCode(long long& st, char c[]) {
    c[0] = (char)('A' + rnd(st, 0, 25));
    c[1] = (char)('A' + rnd(st, 0, 25));
    int num = (int)rnd(st, 100, 999);
    c[2] = '-';
    c[3] = (char)('0' + num / 100);
    c[4] = (char)('0' + (num / 10) % 10);
    c[5] = (char)('0' + num % 10);
    c[6] = '\0';
}

// Tells if the code c equals one of the first n codes. Output: 1 if yes, else 0.
int codeUsed(char code[][7], int n, const char c[]) {
    for (int i = 0; i < n; i++)
        if (strCmp(code[i], c) == 0) return 1;
    return 0;
}

// Creates all N mohallas of the valley. Input: id, N. Output: all arrays and the total demand D.
void genPeople(int id, int N, int type[], int size[], char code[][7], int lr[], int lc[],
               long long dem[], long long& D) {
    long long st;
    startPart(st, id, 1);
    D = 0;
    for (int i = 0; i < N; i++) {
        type[i] = typeFromRoll((int)rnd(st, 1, 100));
        size[i] = (int)rnd(st, sizeLo(type[i]), sizeHi(type[i]));
        do {
            makeCode(st, code[i]);
        } while (codeUsed(code, i, code[i]));
        lr[i] = (int)rnd(st, 0, 99);
        lc[i] = (int)rnd(st, 0, 99);
        dem[i] = (long long)size[i] * perUnit(type[i]);
        D += dem[i];
    }
}

// Prints the people table and the totals by type.
void printPeople(int N, int type[], int size[], char code[][7], int lr[], int lc[], long long dem[], long long D) {
    cout << " No  Code    Type  Size    Demand  Location" << endl;
    for (int i = 0; i < N; i++) {
        cout << setw(3) << i + 1 << "  " << code[i] << "  " << typeChar(type[i]) << setw(8) << size[i]
             << setw(10) << dem[i] << "  (" << lr[i] << ", " << lc[i] << ")" << endl;
    }
    for (int t = 1; t <= 4; t++) {
        int cnt = 0;
        long long sum = 0;
        for (int i = 0; i < N; i++)
            if (type[i] == t) { cnt++; sum += dem[i]; }
        cout << "Type " << typeChar(t) << ": " << cnt << " mohallas, total demand " << sum << endl;
    }
    cout << "Total demand D = " << D << endl;
}

// Builds the P1 signature from the people data.
long long signature1(int N, int type[], int size[], char code[][7], int lr[], int lc[], long long dem[], long long D) {
    long long s = 0;
    for (int i = 0; i < N; i++) {
        sigAdd(s, type[i]);
        sigAdd(s, size[i]);
        for (int k = 0; k < 6; k++) sigAdd(s, code[i][k]);
        sigAdd(s, lr[i]);
        sigAdd(s, lc[i]);
        sigAdd(s, dem[i]);
    }
    sigAdd(s, D);
    return s;
}

// Part 1: creates the people, prints them (if show) and gives the P1 signature in sig.
void part1(int id, int show, long long& sig) {
    int p[13], type[MAXN], size[MAXN], lr[MAXN], lc[MAXN];
    char code[MAXN][7];
    long long dem[MAXN], D;
    computeParams(id, p);
    genPeople(id, p[0], type, size, code, lr, lc, dem, D);
    sig = signature1(p[0], type, size, code, lr, lc, dem, D);
    if (show) {
        cout << "===== PART 1: THE PEOPLE OF THE VALLEY =====" << endl;
        printPeople(p[0], type, size, code, lr, lc, dem, D);
        cout << "P1 SIGNATURE = " << sig << endl;
    }
}

// ===================== Part 2 : sharing the water =====================

// Tells if mohalla i is served before mohalla j in Policy A. Output: 1 if yes.
int servedBefore(int i, int j, int type[], long long dem[], int var) {
    if (type[i] != type[j]) return type[i] < type[j];
    if (dem[i] != dem[j]) return var == 0 ? dem[i] < dem[j] : dem[i] > dem[j];
    return i < j;
}

// Makes the Policy A serving order with selection sort on mohalla numbers. Output: ord[].
void buildOrder(int N, int type[], long long dem[], int var, int ord[]) {
    for (int i = 0; i < N; i++) ord[i] = i;
    for (int i = 0; i < N - 1; i++) {
        int best = i;
        for (int j = i + 1; j < N; j++)
            if (servedBefore(ord[j], ord[best], type, dem, var)) best = j;
        int t = ord[i];
        ord[i] = ord[best];
        ord[best] = t;
    }
}

// Policy A: gives water in serving order. Input: ord, dem, V. Output: a[].
void allocA(int N, int ord[], long long dem[], long long V, long long a[]) {
    long long left = V;
    for (int k = 0; k < N; k++) {
        int i = ord[k];
        if (left >= dem[i]) {
            a[i] = dem[i];
            left -= dem[i];
        } else {
            a[i] = left;
            left = 0;
        }
    }
}

// Policy B (largest remainder) for n demands d[] and V litres. Output: a[].
void shareB(int n, long long d[], long long V, long long a[]) {
    long long D = 0, baseSum = 0, rem[MAXN];
    int mark[MAXN];
    for (int i = 0; i < n; i++) D += d[i];
    for (int i = 0; i < n; i++) {
        a[i] = V * d[i] / D;
        rem[i] = V * d[i] % D;
        baseSum += a[i];
        mark[i] = 0;
    }
    long long left = V - baseSum;
    for (long long t = 0; t < left; t++) {
        int best = -1;
        for (int i = 0; i < n; i++)
            if (mark[i] == 0 && (best == -1 || rem[i] > rem[best])) best = i;
        mark[best] = 1;
        a[best]++;
    }
}

// Total of min(d[i], L) over all i (used by Policy C).
long long fillTotal(int n, long long d[], long long L) {
    long long s = 0;
    for (int i = 0; i < n; i++) s += (d[i] < L ? d[i] : L);
    return s;
}

// Policy C (water-filling / max-min fairness): everybody gets the same level L of litres,
// but never more than its demand; the last few litres go one by one to the unsatisfied ones.
void shareC(int n, long long d[], long long V, long long a[]) {
    long long lo = 0, hi = 0;
    for (int i = 0; i < n; i++) if (d[i] > hi) hi = d[i];
    while (lo < hi) {
        long long mid = (lo + hi + 1) / 2;
        if (fillTotal(n, d, mid) <= V) lo = mid;
        else hi = mid - 1;
    }
    long long left = V - fillTotal(n, d, lo);
    for (int i = 0; i < n; i++) a[i] = (d[i] < lo ? d[i] : lo);
    for (int i = 0; i < n && left > 0; i++)
        if (d[i] > lo) { a[i]++; left--; }
}

// Computes FULL, ZERO, MIN%, AVG% of one policy. Output: m[0..3].
void measures(int N, long long d[], long long a[], long long m[]) {
    long long sumPct = 0;
    m[0] = 0; m[1] = 0; m[2] = 100;
    for (int i = 0; i < N; i++) {
        long long pc = a[i] * 100 / d[i];
        if (a[i] == d[i]) m[0]++;
        if (a[i] == 0) m[1]++;
        if (pc < m[2]) m[2] = pc;
        sumPct += pc;
    }
    m[3] = sumPct / N;
}

// Sorts n numbers from small to large (selection sort, in place).
void sortAsc(int n, long long x[]) {
    for (int i = 0; i < n - 1; i++) {
        int best = i;
        for (int j = i + 1; j < n; j++)
            if (x[j] < x[best]) best = j;
        long long t = x[i];
        x[i] = x[best];
        x[best] = t;
    }
}

// Binary search: how many sorted values are <= X. Output: comps (comparisons), returns the answer.
int binaryCount(long long s[], int N, long long X, int& comps) {
    int lo = 0, hi = N;
    comps = 0;
    while (lo < hi) {
        int mid = (lo + hi) / 2;
        comps++;
        if (s[mid] <= X) lo = mid + 1;
        else hi = mid;
    }
    return lo;
}

// Linear search: how many sorted values are <= X. Output: comps (comparisons), returns the answer.
int linearCount(long long s[], int N, long long X, int& comps) {
    int pos = 0;
    comps = 0;
    while (pos < N) {
        comps++;
        if (s[pos] > X) break;
        pos++;
    }
    return pos;
}

// Prints the table of demands and litres of the three policies.
void printShareTable(int N, long long d[], long long a[], long long b[], long long c[]) {
    cout << " No    Demand    PolicyA    PolicyB    PolicyC" << endl;
    for (int i = 0; i < N; i++)
        cout << setw(3) << i + 1 << setw(10) << d[i] << setw(11) << a[i] << setw(11) << b[i]
             << setw(11) << c[i] << endl;
}

// Prints the four measures of a policy.
void printMeasures(char name, long long m[]) {
    cout << "Policy " << name << ": FULL " << m[0] << ", ZERO " << m[1] << ", MIN% " << m[2]
         << ", AVG% " << m[3] << endl;
}

// Builds the P2 signature from all the Part 2 results.
long long signature2(int N, long long V, long long a[], long long b[], long long ma[], long long mb[],
                     long long X[], int ans[], int bc[], int lcmp[]) {
    long long s = 0;
    sigAdd(s, V);
    for (int i = 0; i < N; i++) sigAdd(s, a[i]);
    for (int i = 0; i < N; i++) sigAdd(s, b[i]);
    for (int k = 0; k < 4; k++) sigAdd(s, ma[k]);
    for (int k = 0; k < 4; k++) sigAdd(s, mb[k]);
    for (int t = 0; t < 3; t++) {
        sigAdd(s, X[t]);
        sigAdd(s, ans[t]);
        sigAdd(s, bc[t]);
        sigAdd(s, lcmp[t]);
    }
    return s;
}

// Part 2: shares the water in three ways, prints (if show), gives the P2 signature in sig.
void part2(int id, int show, long long& sig) {
    int p[13], type[MAXN], size[MAXN], lr[MAXN], lc[MAXN], ord[MAXN];
    char code[MAXN][7];
    long long dem[MAXN], a[MAXN], b[MAXN], c[MAXN], srt[MAXN], D;
    long long ma[4], mb[4], mc[4], X[3];
    int ans[3], bc[3], lcmp[3], ansL[3];
    computeParams(id, p);
    int N = p[0];
    genPeople(id, N, type, size, code, lr, lc, dem, D);
    long long V = D * p[1] / 100;
    buildOrder(N, type, dem, p[2], ord);
    allocA(N, ord, dem, V, a);
    shareB(N, dem, V, b);
    shareC(N, dem, V, c);
    measures(N, dem, a, ma);
    measures(N, dem, b, mb);
    measures(N, dem, c, mc);
    for (int i = 0; i < N; i++) srt[i] = dem[i];
    sortAsc(N, srt);
    X[0] = V / N; X[1] = 50000; X[2] = 250000;
    for (int t = 0; t < 3; t++) {
        ans[t] = binaryCount(srt, N, X[t], bc[t]);
        ansL[t] = linearCount(srt, N, X[t], lcmp[t]);
    }
    sig = signature2(N, V, a, b, ma, mb, X, ans, bc, lcmp);
    if (!show) return;
    cout << "===== PART 2: SHARING THE WATER FAIRLY =====" << endl;
    cout << "V = " << V << endl << "Policy A serving order:";
    for (int k = 0; k < N; k++) cout << " " << ord[k] + 1;
    cout << endl;
    printShareTable(N, dem, a, b, c);
    printMeasures('A', ma);
    printMeasures('B', mb);
    printMeasures('C', mc);
    for (int t = 0; t < 3; t++)
        cout << "X" << t + 1 << " = " << X[t] << ": binary answer " << ans[t] << " (" << bc[t]
             << " comparisons), linear answer " << ansL[t] << " (" << lcmp[t] << " comparisons)" << endl;
    cout << "P2 SIGNATURE = " << sig << endl;
}

// ===================== Part 3 : the emergency tanker =====================

// Draws the M requests (1-based). Output: s[] litres and p[] priorities.
void genRequests(int id, int M, int s[], int pr[]) {
    long long st;
    startPart(st, id, 3);
    for (int j = 1; j <= M; j++) {
        s[j] = (int)rnd(st, 10, 90) * 100;
        pr[j] = (int)rnd(st, 1, 9);
    }
}

// Recursive search (TAKE then SKIP). ver = 1, 2 or 3 (see the assignment).
// Counts every call in calls and keeps the best group in best[], bestP and bestL.
void tankSearch(int ver, int idx, int M, int Q, int s[], int pr[], int rem[], int curL, int curP,
                int cur[], int best[], int& bestP, int& bestL, long long& calls) {
    calls++;
    if (ver == 3 && curP + rem[idx] < bestP) return;
    if (idx > M) {
        if (curL <= Q && (curP > bestP || (curP == bestP && curL < bestL))) {
            bestP = curP;
            bestL = curL;
            for (int j = 1; j <= M; j++) best[j] = cur[j];
        }
        return;
    }
    if (ver == 1 || curL + s[idx] <= Q) {
        cur[idx] = 1;
        tankSearch(ver, idx + 1, M, Q, s, pr, rem, curL + s[idx], curP + pr[idx], cur, best, bestP, bestL, calls);
    }
    cur[idx] = 0;
    tankSearch(ver, idx + 1, M, Q, s, pr, rem, curL, curP, cur, best, bestP, bestL, calls);
}

// Runs one version of the search on requests 1..M with capacity Q.
// Output: best[] (1/0 per request), bestP, bestL, calls.
void runTanker(int ver, int M, int Q, int s[], int pr[], int best[], int& bestP, int& bestL, long long& calls) {
    int rem[MAXM + 3], cur[MAXM + 2];
    rem[M + 1] = 0;
    for (int j = M; j >= 1; j--) rem[j] = rem[j + 1] + pr[j];
    for (int j = 0; j <= M + 1; j++) { cur[j] = 0; best[j] = 0; }
    bestP = 0;
    bestL = 0;
    calls = 0;
    tankSearch(ver, 1, M, Q, s, pr, rem, 0, 0, cur, best, bestP, bestL, calls);
}

// Tells if two versions found exactly the same group. Output: 1 if same.
int sameGroup(int M, int x[], int y[], int px, int py, int lx, int ly) {
    if (px != py || lx != ly) return 0;
    for (int j = 1; j <= M; j++)
        if (x[j] != y[j]) return 0;
    return 1;
}

// Adds the chosen request numbers (small to large) of a group to the signature s.
void sigAddGroup(long long& s, int M, int best[]) {
    for (int j = 1; j <= M; j++)
        if (best[j]) sigAdd(s, j);
}

// Prints the request numbers of a group.
void printGroup(int M, int best[]) {
    for (int j = 1; j <= M; j++)
        if (best[j]) cout << " " << j;
}

// Part 3: the tanker problem with three recursive versions.
void part3(int id, int show, long long& sig) {
    int p[13], s[MAXM + 2], pr[MAXM + 2], bestV[3][MAXM + 2], bP[3], bL[3];
    long long calls[3];
    computeParams(id, p);
    int M = p[3], Q = p[4];
    genRequests(id, M, s, pr);
    for (int v = 0; v < 3; v++)
        runTanker(v + 1, M, Q, s, pr, bestV[v], bP[v], bL[v], calls[v]);
    int same = sameGroup(M, bestV[0], bestV[1], bP[0], bP[1], bL[0], bL[1]) &&
               sameGroup(M, bestV[0], bestV[2], bP[0], bP[2], bL[0], bL[2]);
    int Q4 = (s[1] + s[2] + s[3] + s[4]) / 2, best4[MAXM + 2], bP4, bL4;
    long long c4;
    runTanker(2, 4, Q4, s, pr, best4, bP4, bL4, c4);
    sig = 0;
    for (int j = 1; j <= M; j++) { sigAdd(sig, s[j]); sigAdd(sig, pr[j]); }
    sigAddGroup(sig, M, bestV[0]);
    sigAdd(sig, bP[0]); sigAdd(sig, bL[0]);
    sigAdd(sig, calls[0]); sigAdd(sig, calls[1]); sigAdd(sig, calls[2]);
    sigAdd(sig, Q4);
    sigAddGroup(sig, 4, best4);
    sigAdd(sig, bP4); sigAdd(sig, bL4); sigAdd(sig, c4);
    if (!show) return;
    cout << "===== PART 3: THE EMERGENCY TANKER =====" << endl;
    cout << "Tanker capacity Q = " << Q << ", requests M = " << M << endl;
    for (int j = 1; j <= M; j++)
        cout << "Request " << j << ": " << s[j] << " litres, priority " << pr[j] << endl;
    cout << "Best group:";
    printGroup(M, bestV[0]);
    cout << " (" << bL[0] << " litres, priority " << bP[0] << ")" << endl;
    cout << "Calls: Version 1 = " << calls[0] << ", Version 2 = " << calls[1] << ", Version 3 = " << calls[2] << endl;
    cout << "SAME ANSWER IN ALL VERSIONS: " << (same ? "YES" : "NO") << endl;
    cout << "Small test: Q4 = " << Q4 << ", best group";
    printGroup(4, best4);
    cout << " (" << bL4 << " litres, priority " << bP4 << "), " << c4 << " calls" << endl;
    cout << "P3 SIGNATURE = " << sig << endl;
}

// ===================== Part 4 : map the valley =====================

// Fills the map with raw random heights.
void rawHeights(long long& st, int R, int C, int h[][MAXC]) {
    for (int i = 0; i < R; i++)
        for (int j = 0; j < C; j++)
            h[i][j] = (int)rnd(st, 0, 499);
}

// One smoothing round: each cell becomes the average of itself and its inside neighbours.
void smoothOnce(int R, int C, int h[][MAXC]) {
    int t[MAXR][MAXC];
    for (int i = 0; i < R; i++) {
        for (int j = 0; j < C; j++) {
            int sum = h[i][j], cnt = 1;
            if (i > 0) { sum += h[i - 1][j]; cnt++; }
            if (i < R - 1) { sum += h[i + 1][j]; cnt++; }
            if (j > 0) { sum += h[i][j - 1]; cnt++; }
            if (j < C - 1) { sum += h[i][j + 1]; cnt++; }
            t[i][j] = sum / cnt;
        }
    }
    for (int i = 0; i < R; i++)
        for (int j = 0; j < C; j++)
            h[i][j] = t[i][j];
}

// Adds the valley shape (12 per step away from a random centre).
void addValley(long long& st, int R, int C, int h[][MAXC]) {
    int cr = (int)rnd(st, 0, R - 1);
    int cc = (int)rnd(st, 0, C - 1);
    for (int i = 0; i < R; i++)
        for (int j = 0; j < C; j++)
            h[i][j] += 12 * (absVal(i - cr) + absVal(j - cc));
}

// Places 'count' marks (1 = well, 2 = rock) on free cells.
void placeMarks(long long& st, int R, int C, int kind[][MAXC], int count, int mark) {
    for (int k = 0; k < count; k++) {
        int r, c;
        do {
            r = (int)rnd(st, 0, R - 1);
            c = (int)rnd(st, 0, C - 1);
        } while (kind[r][c] != 0);
        kind[r][c] = mark;
    }
}

// Draws the storm and fills the rain (mm) of every cell.
void stormRain(long long& st, int R, int C, int kind[][MAXC], int rain[][MAXC]) {
    int sr = (int)rnd(st, 0, R - 1);
    int sc = (int)rnd(st, 0, C - 1);
    int P = (int)rnd(st, 60, 120);
    for (int i = 0; i < R; i++) {
        for (int j = 0; j < C; j++) {
            int v = P - 6 * (absVal(i - sr) + absVal(j - sc));
            rain[i][j] = (v < 0 || kind[i][j] == 2) ? 0 : v;
        }
    }
}

// Builds the whole map of the ID: heights, wells, rocks and rain.
void buildMap(int id, int p[], int h[][MAXC], int kind[][MAXC], int rain[][MAXC]) {
    long long st;
    int R = p[5], C = p[6];
    startPart(st, id, 4);
    rawHeights(st, R, C, h);
    for (int k = 0; k < p[7]; k++) smoothOnce(R, C, h);
    addValley(st, R, C, h);
    for (int i = 0; i < R; i++)
        for (int j = 0; j < C; j++)
            kind[i][j] = 0;
    placeMarks(st, R, C, kind, p[9], 1);
    placeMarks(st, R, C, kind, p[10], 2);
    stormRain(st, R, C, kind, rain);
}

// Number of a direction letter (N=0, E=1, S=2, W=3).
int dirIndex(char ch) {
    switch (ch) {
        case 'N': return 0;
        case 'E': return 1;
        case 'S': return 2;
    }
    return 3;
}

// Row step of a direction.
int dRow(int d) {
    if (d == 0) return -1;
    if (d == 2) return 1;
    return 0;
}

// Column step of a direction.
int dCol(int d) {
    if (d == 1) return 1;
    if (d == 3) return -1;
    return 0;
}

// The k-th letter of direction order number dirId.
char orderLetter(int dirId, int k) {
    const char ord[8][5] = {"NESW", "ESWN", "SWNE", "WNES", "NWSE", "WSEN", "SENW", "ENWS"};
    return ord[dirId][k];
}

// Direction in which the water of cell (r,c) flows (0..3), or -1 if the cell is a sink.
int flowDir(int r, int c, int R, int C, int h[][MAXC], int kind[][MAXC], int dirId) {
    if (kind[r][c] == 1) return -1;
    int best = -1, bestH = h[r][c];
    for (int k = 0; k < 4; k++) {
        int d = dirIndex(orderLetter(dirId, k));
        int nr = r + dRow(d), nc = c + dCol(d);
        if (nr < 0 || nr >= R || nc < 0 || nc >= C) continue;
        if (kind[nr][nc] == 2) continue;
        if (h[nr][nc] < bestH) {
            bestH = h[nr][nc];
            best = d;
        }
    }
    return best;
}

// Finds the sink of cell (r,c) WITH memory (recursive). Counts calls. Output: outR, outC.
void findSinkMem(int r, int c, int R, int C, int dirId, int h[][MAXC], int kind[][MAXC],
                 int sinkR[][MAXC], int sinkC[][MAXC], int& calls, int& outR, int& outC) {
    calls++;
    if (sinkR[r][c] != -1) {
        outR = sinkR[r][c];
        outC = sinkC[r][c];
        return;
    }
    int d = flowDir(r, c, R, C, h, kind, dirId);
    if (d == -1) {
        outR = r;
        outC = c;
    } else {
        findSinkMem(r + dRow(d), c + dCol(d), R, C, dirId, h, kind, sinkR, sinkC, calls, outR, outC);
    }
    sinkR[r][c] = outR;
    sinkC[r][c] = outC;
}

// Finds the sink of cell (r,c) WITHOUT memory (recursive). Counts calls. Output: outR, outC.
void findSinkNo(int r, int c, int R, int C, int dirId, int h[][MAXC], int kind[][MAXC],
                int& calls, int& outR, int& outC) {
    calls++;
    int d = flowDir(r, c, R, C, h, kind, dirId);
    if (d == -1) {
        outR = r;
        outC = c;
    } else {
        findSinkNo(r + dRow(d), c + dCol(d), R, C, dirId, h, kind, calls, outR, outC);
    }
}

// Letter name of basin number b (A..Z then a..z).
char letterOf(int b) {
    if (b < 26) return (char)('A' + b);
    if (b < 52) return (char)('a' + b - 26);
    return '?';
}

// Tells if sink x must come before sink y in the naming order (lower first, then row, then column).
int sinkBefore(int xr, int xc, int yr, int yc, int h[][MAXC]) {
    if (h[xr][xc] != h[yr][yc]) return h[xr][xc] < h[yr][yc];
    if (xr != yr) return xr < yr;
    return xc < yc;
}

// Finds all basins, names them, and counts cells and water of each.
// Output: nb, bsr/bsc (sink places), bcells, bwater and the basin map bm.
void collectBasins(int R, int C, int h[][MAXC], int kind[][MAXC], int rain[][MAXC], int sinkR[][MAXC],
                   int sinkC[][MAXC], char bm[][MAXC], int& nb, int bsr[], int bsc[], int bcells[], long long bwater[]) {
    nb = 0;
    for (int i = 0; i < R; i++)
        for (int j = 0; j < C; j++)
            if (kind[i][j] != 2 && sinkR[i][j] == i && sinkC[i][j] == j) {
                bsr[nb] = i;
                bsc[nb] = j;
                nb++;
            }
    for (int a = 0; a < nb - 1; a++) {
        int best = a;
        for (int b = a + 1; b < nb; b++)
            if (sinkBefore(bsr[b], bsc[b], bsr[best], bsc[best], h)) best = b;
        int t = bsr[a]; bsr[a] = bsr[best]; bsr[best] = t;
        t = bsc[a]; bsc[a] = bsc[best]; bsc[best] = t;
    }
    for (int b = 0; b < nb; b++) { bcells[b] = 0; bwater[b] = 0; }
    for (int i = 0; i < R; i++) {
        for (int j = 0; j < C; j++) {
            if (kind[i][j] == 2) { bm[i][j] = '#'; continue; }
            int b = 0;
            while (bsr[b] != sinkR[i][j] || bsc[b] != sinkC[i][j]) b++;
            bm[i][j] = letterOf(b);
            bcells[b]++;
            bwater[b] += (long long)rain[i][j] * 200;
        }
    }
}

// Finds the sink of every cell (both versions), the basins and the call counts.
void analyzeMap(int R, int C, int dirId, int h[][MAXC], int kind[][MAXC], int rain[][MAXC],
                int sinkR[][MAXC], int sinkC[][MAXC], char bm[][MAXC], int& nb, int bsr[], int bsc[],
                int bcells[], long long bwater[], int& callsM, int& callsN) {
    int tr, tc;
    callsM = 0;
    callsN = 0;
    for (int i = 0; i < R; i++)
        for (int j = 0; j < C; j++) { sinkR[i][j] = -1; sinkC[i][j] = -1; }
    for (int i = 0; i < R; i++)
        for (int j = 0; j < C; j++)
            if (kind[i][j] != 2) findSinkMem(i, j, R, C, dirId, h, kind, sinkR, sinkC, callsM, tr, tc);
    for (int i = 0; i < R; i++)
        for (int j = 0; j < C; j++)
            if (kind[i][j] != 2) findSinkNo(i, j, R, C, dirId, h, kind, callsN, tr, tc);
    collectBasins(R, C, h, kind, rain, sinkR, sinkC, bm, nb, bsr, bsc, bcells, bwater);
}

// Builds the map of an ID and analyzes it completely.
void fullMap(int id, int p[], int h[][MAXC], int kind[][MAXC], int rain[][MAXC], int sinkR[][MAXC],
             int sinkC[][MAXC], char bm[][MAXC], int& nb, int bsr[], int bsc[], int bcells[],
             long long bwater[], int& callsM, int& callsN) {
    buildMap(id, p, h, kind, rain);
    analyzeMap(p[5], p[6], p[8], h, kind, rain, sinkR, sinkC, bm, nb, bsr, bsc, bcells, bwater, callsM, callsN);
}

// Prints the height map.
void printHeights(int R, int C, int h[][MAXC]) {
    for (int i = 0; i < R; i++) {
        for (int j = 0; j < C; j++) cout << setw(5) << h[i][j];
        cout << endl;
    }
}

// Prints the flow map (^ > v < arrows, o sink, W well, # rock).
void printFlow(int R, int C, int dirId, int h[][MAXC], int kind[][MAXC]) {
    const char arrows[5] = {'^', '>', 'v', '<', 'o'};
    for (int i = 0; i < R; i++) {
        for (int j = 0; j < C; j++) {
            if (kind[i][j] == 2) cout << '#';
            else if (kind[i][j] == 1) cout << 'W';
            else {
                int d = flowDir(i, j, R, C, h, kind, dirId);
                cout << arrows[d == -1 ? 4 : d];
            }
        }
        cout << endl;
    }
}

// Prints the basin map.
void printBasinMap(int R, int C, char bm[][MAXC]) {
    for (int i = 0; i < R; i++) {
        for (int j = 0; j < C; j++) cout << bm[i][j];
        cout << endl;
    }
}

// Prints the basin table and the call counts.
void printBasinTable(int nb, int h[][MAXC], int kind[][MAXC], int bsr[], int bsc[], int bcells[],
                     long long bwater[], int callsM, int callsN) {
    cout << "Basin  SinkRow  SinkCol  SinkHeight  Type     Cells  Water(litres)" << endl;
    for (int b = 0; b < nb; b++)
        cout << setw(3) << letterOf(b) << setw(9) << bsr[b] << setw(9) << bsc[b] << setw(12)
             << h[bsr[b]][bsc[b]] << "  " << (kind[bsr[b]][bsc[b]] == 1 ? "WELL   " : "NATURAL")
             << setw(7) << bcells[b] << setw(15) << bwater[b] << endl;
    cout << "Calls with memory: " << callsM << endl;
    cout << "Calls without memory: " << callsN << endl;
}

// Builds the P4 signature.
long long signature4(int R, int C, int h[][MAXC], char bm[][MAXC], int nb, int bsr[], int bsc[],
                     int bcells[], long long bwater[], int callsM, int callsN) {
    long long s = 0;
    for (int i = 0; i < R; i++)
        for (int j = 0; j < C; j++) sigAdd(s, h[i][j]);
    for (int i = 0; i < R; i++)
        for (int j = 0; j < C; j++) sigAdd(s, bm[i][j]);
    for (int b = 0; b < nb; b++) {
        sigAdd(s, bsr[b]);
        sigAdd(s, bsc[b]);
        sigAdd(s, bcells[b]);
        sigAdd(s, bwater[b]);
    }
    sigAdd(s, callsM);
    sigAdd(s, callsN);
    return s;
}

// Part 4: builds the map, finds the basins, prints (if show), gives the P4 signature.
void part4(int id, int show, long long& sig) {
    int p[13], h[MAXR][MAXC], kind[MAXR][MAXC], rain[MAXR][MAXC], sinkR[MAXR][MAXC], sinkC[MAXR][MAXC];
    int nb, bsr[MAXB], bsc[MAXB], bcells[MAXB], callsM, callsN;
    char bm[MAXR][MAXC];
    long long bwater[MAXB];
    computeParams(id, p);
    fullMap(id, p, h, kind, rain, sinkR, sinkC, bm, nb, bsr, bsc, bcells, bwater, callsM, callsN);
    sig = signature4(p[5], p[6], h, bm, nb, bsr, bsc, bcells, bwater, callsM, callsN);
    if (!show) return;
    cout << "===== PART 4: MAP THE VALLEY =====" << endl;
    cout << "Height map:" << endl;
    printHeights(p[5], p[6], h);
    cout << "Flow map:" << endl;
    printFlow(p[5], p[6], p[8], h, kind);
    cout << "Basin map:" << endl;
    printBasinMap(p[5], p[6], bm);
    printBasinTable(nb, h, kind, bsr, bsc, bcells, bwater, callsM, callsN);
    cout << "P4 SIGNATURE = " << sig << endl;
}

// Test of Part 4 on a map given by the user (no wells, rocks or rain).
void testMapRun(int R, int C, int dirId, int h[][MAXC]) {
    int kind[MAXR][MAXC], rain[MAXR][MAXC], sinkR[MAXR][MAXC], sinkC[MAXR][MAXC];
    int nb, bsr[MAXB], bsc[MAXB], bcells[MAXB], callsM, callsN;
    char bm[MAXR][MAXC];
    long long bwater[MAXB];
    for (int i = 0; i < R; i++)
        for (int j = 0; j < C; j++) { kind[i][j] = 0; rain[i][j] = 0; }
    analyzeMap(R, C, dirId, h, kind, rain, sinkR, sinkC, bm, nb, bsr, bsc, bcells, bwater, callsM, callsN);
    cout << "Flow map:" << endl;
    printFlow(R, C, dirId, h, kind);
    cout << "Basin map:" << endl;
    printBasinMap(R, C, bm);
    printBasinTable(nb, h, kind, bsr, bsc, bcells, bwater, callsM, callsN);
}

// ===================== Part 5 : connect the reservoirs =====================

// Makes the pipe matrix A (NR x NR) of an ID.
void genPipes(int id, int NR, long long A[][MAXNR]) {
    long long st;
    startPart(st, id, 5);
    for (int i = 0; i < NR; i++)
        for (int j = 0; j < NR; j++) A[i][j] = 0;
    for (int u = 0; u < NR; u++)
        for (int v = u + 1; v < NR; v++)
            if (rnd(st, 1, 100) <= 40) { A[u][v] = 1; A[v][u] = 1; }
    for (int v = 1; v < NR; v++) {
        int has = 0;
        for (int u = 0; u < v; u++)
            if (A[u][v] == 1) has = 1;
        if (!has) { A[v - 1][v] = 1; A[v][v - 1] = 1; }
    }
}

// Lists all pipes in order (by first letter, then second). Output: pu[], pv[]; returns the number of pipes.
int listPipes(int n, long long A[][MAXNR], int pu[], int pv[]) {
    int m = 0;
    for (int u = 0; u < n; u++)
        for (int v = u + 1; v < n; v++)
            if (A[u][v] == 1) { pu[m] = u; pv[m] = v; m++; }
    return m;
}

// Multiplies two n x n matrices (mod 1000003). Output: Z = X * Y.
void matMul(int n, long long X[][MAXNR], long long Y[][MAXNR], long long Z[][MAXNR]) {
    long long T[MAXNR][MAXNR];
    for (int i = 0; i < n; i++) {
        for (int j = 0; j < n; j++) {
            long long s = 0;
            for (int k = 0; k < n; k++) s = (s + (X[i][k] * Y[k][j]) % MODW) % MODW;
            T[i][j] = s;
        }
    }
    for (int i = 0; i < n; i++)
        for (int j = 0; j < n; j++) Z[i][j] = T[i][j];
}

// Copies matrix src to dst.
void matCopy(int n, long long src[][MAXNR], long long dst[][MAXNR]) {
    for (int i = 0; i < n; i++)
        for (int j = 0; j < n; j++) dst[i][j] = src[i][j];
}

// Method 1: W = A^K by repeated multiplication. Output: W, mults (number of multiplications).
void powerIter(int n, long long A[][MAXNR], int K, long long W[][MAXNR], long long& mults) {
    matCopy(n, A, W);
    mults = 0;
    for (int t = 1; t < K; t++) {
        matMul(n, W, A, W);
        mults++;
    }
}

// Method 2 (recursive): W = A^k. Output: W; mults is increased for every multiplication.
void powerRec(int n, long long A[][MAXNR], int k, long long W[][MAXNR], long long& mults) {
    if (k == 1) {
        matCopy(n, A, W);
        return;
    }
    long long H[MAXNR][MAXNR];
    powerRec(n, A, k / 2, H, mults);
    matMul(n, H, H, W);
    mults++;
    if (k % 2 == 1) {
        matMul(n, W, A, W);
        mults++;
    }
}

// Number of pipes at reservoir i.
int degreeOf(int n, long long A[][MAXNR], int i) {
    int d = 0;
    for (int j = 0; j < n; j++) d += (int)A[i][j];
    return d;
}

// Recursive determinant (expands along row 0 for every column). Counts calls.
long long detRec(long long m[][MAXNR], int s, long long& calls) {
    calls++;
    if (s == 1) return m[0][0];
    long long total = 0;
    for (int col = 0; col < s; col++) {
        long long sub[MAXNR][MAXNR];
        for (int i = 1; i < s; i++) {
            int cc = 0;
            for (int j = 0; j < s; j++)
                if (j != col) { sub[i - 1][cc] = m[i][j]; cc++; }
        }
        long long v = detRec(sub, s - 1, calls);
        if (col % 2 == 0) total += m[0][col] * v;
        else total -= m[0][col] * v;
    }
    return total;
}

// Method 1 for pipe plans (Kirchhoff). Output: calls of det; returns the number of plans.
long long plansByDet(int n, long long A[][MAXNR], long long& calls) {
    long long L[MAXNR][MAXNR];
    calls = 0;
    if (n == 1) return 1;
    for (int i = 0; i < n; i++)
        for (int j = 0; j < n; j++)
            L[i][j] = (i == j) ? degreeOf(n, A, i) : -A[i][j];
    return detRec(L, n - 1, calls);
}

// Recursive visit: marks every reservoir reachable from u in graph G. cnt counts visited ones.
void visitRec(int u, int n, int G[][MAXNR], int seen[], int& cnt) {
    seen[u] = 1;
    cnt++;
    for (int v = 0; v < n; v++)
        if (G[u][v] == 1 && seen[v] == 0) visitRec(v, n, G, seen, cnt);
}

// Tells if the chosen group of pipes (sel[0..k-1]) connects all n reservoirs.
int groupConnects(int n, int k, int sel[], int pu[], int pv[]) {
    int G[MAXNR][MAXNR], seen[MAXNR], cnt = 0;
    for (int i = 0; i < n; i++) {
        seen[i] = 0;
        for (int j = 0; j < n; j++) G[i][j] = 0;
    }
    for (int t = 0; t < k; t++) {
        G[pu[sel[t]]][pv[sel[t]]] = 1;
        G[pv[sel[t]]][pu[sel[t]]] = 1;
    }
    visitRec(0, n, G, seen, cnt);
    return cnt == n;
}

// Method 2: builds every group of 'need' pipes (increasing numbers) and checks it.
void chooseRec(int start, int taken, int need, int m, int n, int pu[], int pv[], int sel[],
               long long& groups, long long& plans) {
    if (taken == need) {
        groups++;
        if (groupConnects(n, need, sel, pu, pv)) plans++;
        return;
    }
    for (int i = start; i < m; i++) {
        sel[taken] = i;
        chooseRec(i + 1, taken + 1, need, m, n, pu, pv, sel, groups, plans);
    }
}

// Counts pipe plans with both methods. Output: plansDet, detCalls, groups, plansEnum.
void plansBoth(int n, int m, long long A[][MAXNR], int pu[], int pv[], long long& plansDet,
               long long& detCalls, long long& groups, long long& plansEnum) {
    int sel[MAXP];
    plansDet = plansByDet(n, A, detCalls);
    groups = 0;
    plansEnum = 0;
    chooseRec(0, 0, n - 1, m, n, pu, pv, sel, groups, plansEnum);
}

// Prints a matrix with a title.
void printMatrix(const char title[], int n, long long M[][MAXNR]) {
    cout << title << endl;
    for (int i = 0; i < n; i++) {
        for (int j = 0; j < n; j++) cout << setw(8) << M[i][j];
        cout << endl;
    }
}

// Prints the pipe list as letter pairs.
void printPipeList(int m, int pu[], int pv[]) {
    cout << "Pipes (" << m << "):";
    for (int t = 0; t < m; t++) cout << " " << (char)('A' + pu[t]) << (char)('A' + pv[t]);
    cout << endl;
}

// Builds the P5 signature.
long long signature5(int n, int m, int pu[], int pv[], long long W[][MAXNR], long long mul1, long long mul2,
                     long long pd, long long dc, long long gr, long long pe) {
    long long s = 0;
    sigAdd(s, n);
    sigAdd(s, m);
    for (int t = 0; t < m; t++) { sigAdd(s, pu[t]); sigAdd(s, pv[t]); }
    for (int i = 0; i < n; i++)
        for (int j = 0; j < n; j++) sigAdd(s, W[i][j]);
    sigAdd(s, mul1);
    sigAdd(s, mul2);
    sigAdd(s, pd);
    sigAdd(s, dc);
    sigAdd(s, gr);
    sigAdd(s, pe);
    return s;
}

// Prints the diagonal of A^2 and the number of pipes at each reservoir.
void printDiagonal(int n, long long A[][MAXNR]) {
    cout << "Diagonal of A^2:";
    for (int i = 0; i < n; i++) {
        long long s = 0;
        for (int k = 0; k < n; k++) s += A[i][k] * A[k][i];
        cout << " " << s;
    }
    cout << endl << "Pipes at each reservoir:";
    for (int i = 0; i < n; i++) cout << " " << degreeOf(n, A, i);
    cout << endl;
}

// Part 5: pipes, walks and pipe plans. Prints (if show) and gives the P5 signature.
void part5(int id, int show, long long& sig) {
    int p[13], pu[MAXP], pv[MAXP];
    long long A[MAXNR][MAXNR], W1[MAXNR][MAXNR], W2[MAXNR][MAXNR];
    long long mul1, mul2 = 0, pd, dc, gr, pe;
    computeParams(id, p);
    int n = p[11];
    genPipes(id, n, A);
    int m = listPipes(n, A, pu, pv);
    powerIter(n, A, p[12], W1, mul1);
    powerRec(n, A, p[12], W2, mul2);
    plansBoth(n, m, A, pu, pv, pd, dc, gr, pe);
    sig = signature5(n, m, pu, pv, W1, mul1, mul2, pd, dc, gr, pe);
    if (!show) return;
    cout << "===== PART 5: CONNECT THE RESERVOIRS =====" << endl;
    printPipeList(m, pu, pv);
    printMatrix("Matrix A:", n, A);
    printDiagonal(n, A);
    printMatrix("Matrix W = A^K (mod 1000003):", n, W1);
    cout << "Both methods give the same W: ";
    int same = 1;
    for (int i = 0; i < n; i++)
        for (int j = 0; j < n; j++)
            if (W1[i][j] != W2[i][j]) same = 0;
    cout << (same ? "YES" : "NO") << endl;
    cout << "Multiplications: " << mul1 << " (Method 1), " << mul2 << " (Method 2)" << endl;
    cout << "Pipe plans by determinant: " << pd << " (det calls " << dc << ")" << endl;
    cout << "Pipe plans by trying groups: " << pe << " (groups checked " << gr << ")" << endl;
    cout << "P5 SIGNATURE = " << sig << endl;
}

// ===================== Part 6 : control room =====================

// Position of a basin letter in the naming order (A=0 ... z=51).
int letterIndex(char ch) {
    if (ch >= 'A' && ch <= 'Z') return ch - 'A';
    return 26 + (ch - 'a');
}

// Writes a number as digits into out starting at pos (recursive).
void putNumber(char out[], int& pos, int n) {
    if (n >= 10) putNumber(out, pos, n / 10);
    out[pos] = (char)('0' + n % 10);
    pos++;
}

// Run-length encodes one row of the basin map into out at pos.
void encodeRow(const char row[], int C, char out[], int& pos) {
    int j = 0;
    while (j < C) {
        int k = j;
        while (k < C && row[k] == row[j]) k++;
        if (k - j > 1) putNumber(out, pos, k - j);
        out[pos] = row[j];
        pos++;
        j = k;
    }
}

// Builds the SMS report text. Output: rep; returns its length.
int buildReport(int id, int R, int C, char bm[][MAXC], char rep[]) {
    int pos = 0;
    const char pre[] = "KAREZ";
    for (int i = 0; pre[i] != '\0'; i++) { rep[pos] = pre[i]; pos++; }
    for (int d = 100000; d >= 1; d /= 10) { rep[pos] = (char)('0' + (id / d) % 10); pos++; }
    rep[pos] = ':';
    pos++;
    for (int r = 0; r < R; r++) {
        if (r > 0) { rep[pos] = '/'; pos++; }
        encodeRow(bm[r], C, rep, pos);
    }
    rep[pos] = '\0';
    return pos;
}

// Hash of a text as given in the assignment.
long long hashText(const char s[], int len) {
    long long h = 0;
    for (int i = 0; i < len; i++) h = (h * 131 + s[i]) % MODS;
    return h;
}

// Decodes the report back into dec and compares it with the basin map. Returns 1 if equal.
int roundTripOk(const char rep[], int len, int R, int C, char bm[][MAXC]) {
    char dec[MAXR][MAXC];
    int pos = 0, r = 0, c = 0;
    while (pos < len && rep[pos] != ':') pos++;
    pos++;
    while (pos < len) {
        if (rep[pos] == '/') { r++; c = 0; pos++; continue; }
        int cnt = 0, has = 0;
        while (pos < len && rep[pos] >= '0' && rep[pos] <= '9') {
            cnt = cnt * 10 + (rep[pos] - '0');
            pos++;
            has = 1;
        }
        if (!has) cnt = 1;
        if (pos >= len) return 0;
        char ch = rep[pos];
        pos++;
        for (int k = 0; k < cnt; k++) {
            if (r >= R || c >= C) return 0;
            dec[r][c] = ch;
            c++;
        }
    }
    if (r != R - 1 || c != C) return 0;
    for (int i = 0; i < R; i++)
        for (int j = 0; j < C; j++)
            if (dec[i][j] != bm[i][j]) return 0;
    return 1;
}

// Gives water to the mohallas from the basins they stand in.
// Output: gets[], letter[] (basin letter or '#'), delivered, cut (cut off count), left (water left).
void supplyBasins(int N, int R, int C, int lr[], int lc[], long long dem[], char bm[][MAXC], int kind[][MAXC],
                  int nb, long long bwater[], long long gets[], char letter[], long long& delivered,
                  int& cut, long long& left) {
    delivered = 0;
    cut = 0;
    left = 0;
    for (int i = 0; i < N; i++) {
        int row = lr[i] * R / 100, col = lc[i] * C / 100;
        gets[i] = 0;
        if (kind[row][col] == 2) { letter[i] = '#'; cut++; }
        else letter[i] = bm[row][col];
    }
    for (int b = 0; b < nb; b++) {
        int idx[MAXN], cnt = 0;
        long long dd[MAXN], aa[MAXN], tot = 0;
        for (int i = 0; i < N; i++)
            if (letter[i] == letterOf(b)) { idx[cnt] = i; dd[cnt] = dem[i]; tot += dem[i]; cnt++; }
        if (tot <= bwater[b]) {
            for (int k = 0; k < cnt; k++) aa[k] = dd[k];
            left += bwater[b] - tot;
        } else {
            shareB(cnt, dd, bwater[b], aa);
        }
        for (int k = 0; k < cnt; k++) { gets[idx[k]] = aa[k]; delivered += aa[k]; }
    }
}

// Prints the SMS report data and the supply table.
void printSupply(int N, char code[][7], char letter[], long long dem[], long long gets[], long long delivered,
                 int cut, long long left) {
    cout << " No  Code    Basin    Demand  Received  Percent" << endl;
    for (int i = 0; i < N; i++) {
        cout << setw(3) << i + 1 << "  " << code[i] << setw(5) << letter[i] << setw(11) << dem[i] << setw(10)
             << gets[i] << setw(7) << gets[i] * 100 / dem[i] << "%";
        if (letter[i] == '#') cout << "  CUT OFF";
        cout << endl;
    }
    cout << "Litres delivered: " << delivered << endl;
    cout << "Mohallas cut off: " << cut << endl;
    cout << "Water left in all basins: " << left << endl;
}

// Part 6: SMS report and basin supply. Prints (if show) and gives the P6 signature.
void part6(int id, int show, long long& sig) {
    int p[13], type[MAXN], size[MAXN], lr[MAXN], lc[MAXN];
    int h[MAXR][MAXC], kind[MAXR][MAXC], rain[MAXR][MAXC], sinkR[MAXR][MAXC], sinkC[MAXR][MAXC];
    int nb, bsr[MAXB], bsc[MAXB], bcells[MAXB], callsM, callsN, cut;
    char code[MAXN][7], bm[MAXR][MAXC], rep[2200], letter[MAXN];
    long long dem[MAXN], gets[MAXN], bwater[MAXB], D, delivered, left;
    computeParams(id, p);
    int N = p[0];
    genPeople(id, N, type, size, code, lr, lc, dem, D);
    fullMap(id, p, h, kind, rain, sinkR, sinkC, bm, nb, bsr, bsc, bcells, bwater, callsM, callsN);
    int len = buildReport(id, p[5], p[6], bm, rep);
    long long hv = hashText(rep, len);
    int sms = (len + 159) / 160;
    supplyBasins(N, p[5], p[6], lr, lc, dem, bm, kind, nb, bwater, gets, letter, delivered, cut, left);
    sig = 0;
    sigAdd(sig, len); sigAdd(sig, sms); sigAdd(sig, hv);
    for (int i = 0; i < N; i++) { sigAdd(sig, letter[i]); sigAdd(sig, gets[i]); }
    sigAdd(sig, delivered); sigAdd(sig, left);
    if (!show) return;
    cout << "===== PART 6: THE CONTROL ROOM =====" << endl;
    cout << "Report: " << rep << endl;
    cout << "Length " << len << ", SMS needed " << sms << ", hash " << hv << endl;
    cout << "ROUND TRIP: " << (roundTripOk(rep, len, p[5], p[6], bm) ? "OK" : "FAILED") << endl;
    printSupply(N, code, letter, dem, gets, delivered, cut, left);
    cout << "P6 SIGNATURE = " << sig << endl;
}

// Runs part k (0 to 6). Output: its signature in sig.
void runPart(int k, int id, int show, long long& sig) {
    switch (k) {
        case 0: part0(id, show, sig); break;
        case 1: part1(id, show, sig); break;
        case 2: part2(id, show, sig); break;
        case 3: part3(id, show, sig); break;
        case 4: part4(id, show, sig); break;
        case 5: part5(id, show, sig); break;
        default: part6(id, show, sig); break;
    }
}

// Computes the signatures of all 7 parts (printing the parts if show).
void computeSigs(int id, int show, long long sigs[]) {
    for (int k = 0; k < 7; k++) runPart(k, id, show, sigs[k]);
}

// Prints P0 to P6 and the FINAL signature.
void printSigs(long long sigs[]) {
    long long fin = 0;
    cout << "===== SIGNATURES =====" << endl;
    for (int k = 0; k < 7; k++) {
        cout << "P" << k << " SIGNATURE = " << sigs[k] << endl;
        sigAdd(fin, sigs[k]);
    }
    cout << "FINAL = " << fin << endl;
}

// FIND command: sorts the codes, then binary search. Prints the result and comparisons.
void cmdFind(int id, const char target[]) {
    int p[13], type[MAXN], size[MAXN], lr[MAXN], lc[MAXN], idx[MAXN];
    char code[MAXN][7];
    long long dem[MAXN], D;
    computeParams(id, p);
    int N = p[0];
    genPeople(id, N, type, size, code, lr, lc, dem, D);
    for (int i = 0; i < N; i++) idx[i] = i;
    for (int i = 0; i < N - 1; i++) {
        int best = i;
        for (int j = i + 1; j < N; j++)
            if (strCmp(code[idx[j]], code[idx[best]]) < 0) best = j;
        int t = idx[i]; idx[i] = idx[best]; idx[best] = t;
    }
    int lo = 0, hi = N - 1, comps = 0, found = -1;
    while (lo <= hi && found == -1) {
        int mid = (lo + hi) / 2;
        int cmp = strCmp(code[idx[mid]], target);
        comps++;
        if (cmp == 0) found = idx[mid];
        else if (cmp < 0) lo = mid + 1;
        else hi = mid - 1;
    }
    if (found == -1) { cout << "NOT FOUND: " << target << " (" << comps << " comparisons)" << endl; return; }
    cout << "FOUND: mohalla " << found + 1 << " (" << code[found] << "), type " << typeChar(type[found])
         << ", size " << size[found] << ", demand " << dem[found] << ", location (" << lr[found] << ", "
         << lc[found] << "), " << comps << " comparisons" << endl;
}

// Checks that words[k] is a good number. Output: v. Prints the error and returns 0 if not good.
int needNumber(char words[][102], int nw, int k, int& v) {
    if (k >= nw) { cout << "ERROR: missing value" << endl; return 0; }
    if (!textToNumber(words[k], v)) { cout << "ERROR: bad number" << endl; return 0; }
    return 1;
}

// TESTMAP r c: reads r lines of c heights and tests Part 4 on them.
void cmdTestMap(char words[][102], int nw, int id) {
    int r, c, p[13], h[MAXR][MAXC], bad = 0;
    char line[101], wd[MAXC][102];
    if (!needNumber(words, nw, 1, r) || !needNumber(words, nw, 2, c)) return;
    if (r < 1 || r > MAXR || c < 1 || c > MAXC) { cout << "ERROR: bad number" << endl; return; }
    for (int i = 0; i < r; i++) {
        if (!cin.getline(line, 101)) { bad = 1; break; }
        int cnt = splitWords(line, wd, MAXC);
        for (int j = 0; j < c; j++) {
            if (j >= cnt) { bad = 1; h[i][j] = 0; }
            else if (!textToNumber(wd[j], h[i][j])) { bad = 2; h[i][j] = 0; }
        }
    }
    if (bad == 1) { cout << "ERROR: missing value" << endl; return; }
    if (bad == 2) { cout << "ERROR: bad number" << endl; return; }
    computeParams(id, p);
    testMapRun(r, c, p[8], h);
}

// TESTPIPES n m: reads m pipes like "A B" and counts the plans with both methods.
void cmdTestPipes(char words[][102], int nw) {
    int n, m, bad = 0, pu[MAXP], pv[MAXP];
    long long A[MAXNR][MAXNR], pd, dc, gr, pe;
    char line[101], wd[4][102];
    if (!needNumber(words, nw, 1, n) || !needNumber(words, nw, 2, m)) return;
    if (n < 2 || n > MAXNR || m < 0 || m > MAXP) { cout << "ERROR: bad number" << endl; return; }
    for (int i = 0; i < n; i++)
        for (int j = 0; j < n; j++) A[i][j] = 0;
    for (int t = 0; t < m; t++) {
        if (!cin.getline(line, 101) || splitWords(line, wd, 4) < 2) { bad = 1; continue; }
        toUpperStr(wd[0]);
        toUpperStr(wd[1]);
        int u = wd[0][0] - 'A', v = wd[1][0] - 'A';
        if (u < 0 || u >= n || v < 0 || v >= n || u == v) { bad = 2; continue; }
        A[u][v] = 1;
        A[v][u] = 1;
    }
    if (bad == 1) { cout << "ERROR: missing value" << endl; return; }
    if (bad == 2) { cout << "ERROR: bad number" << endl; return; }
    int cnt = listPipes(n, A, pu, pv);
    plansBoth(n, cnt, A, pu, pv, pd, dc, gr, pe);
    printPipeList(cnt, pu, pv);
    cout << "Pipe plans by determinant: " << pd << " (det calls " << dc << ")" << endl;
    cout << "Pipe plans by trying groups: " << pe << " (groups checked " << gr << ")" << endl;
}

// Prints the list of commands.
void printHelp() {
    cout << "Commands:" << endl;
    cout << "  ID n            set your ID (0 to 999999) and print Part 0" << endl;
    cout << "  PARAMS          print Part 0" << endl;
    cout << "  PEOPLE          print Part 1" << endl;
    cout << "  SHARE           print Part 2" << endl;
    cout << "  TANKER          print Part 3" << endl;
    cout << "  MAP             print Part 4" << endl;
    cout << "  PIPES           print Part 5" << endl;
    cout << "  REPORT          print Part 6" << endl;
    cout << "  FIND code       find a mohalla by its code" << endl;
    cout << "  TESTMAP r c     test Part 4 on your own map (next r lines)" << endl;
    cout << "  TESTPIPES n m   test Part 5 on your own network (next m lines, n up to 8)" << endl;
    cout << "  ALL             print Parts 0 to 6, then all signatures" << endl;
    cout << "  SIGN            print only the signatures" << endl;
    cout << "  HELP / QUIT     list the commands / stop the program" << endl;
}

// Gives the command number of a capital-letter word (0 if unknown).
int commandNumber(const char w[]) {
    const char names[15][10] = {"ID", "PARAMS", "PEOPLE", "SHARE", "TANKER", "MAP", "PIPES", "REPORT",
                                "FIND", "TESTMAP", "TESTPIPES", "ALL", "SIGN", "HELP", "QUIT"};
    for (int i = 0; i < 15; i++)
        if (strCmp(w, names[i]) == 0) return i + 1;
    return 0;
}

// Executes the ID command (set the ID and print Part 0).
void cmdId(char words[][102], int nw, int& id, int& idSet) {
    int v;
    long long sig;
    if (!needNumber(words, nw, 1, v)) return;
    if (v > 999999) { cout << "ERROR: ID must be from 0 to 999999" << endl; return; }
    id = v;
    idSet = 1;
    part0(id, 1, sig);
}

// Executes one command line (already split). Returns 1 if the program must stop.
int dispatch(char words[][102], int nw, int& id, int& idSet) {
    int cmd = commandNumber(words[0]);
    long long sig, sigs[7];
    if (cmd == 0) { cout << "ERROR: unknown command" << endl; return 0; }
    if (cmd == 15) return 1;
    if (cmd == 14) { printHelp(); return 0; }
    if (cmd != 1 && !idSet) { cout << "ERROR: give ID first" << endl; return 0; }
    switch (cmd) {
        case 1: cmdId(words, nw, id, idSet); break;
        case 2: case 3: case 4: case 5: case 6: case 7: case 8: runPart(cmd == 2 ? 0 : cmd - 2, id, 1, sig); break;
        case 9:
            if (nw < 2) { cout << "ERROR: missing value" << endl; break; }
            toUpperStr(words[1]);
            cmdFind(id, words[1]);
            break;
        case 10: cmdTestMap(words, nw, id); break;
        case 11: cmdTestPipes(words, nw); break;
        case 12: computeSigs(id, 1, sigs); printSigs(sigs); break;
        default: computeSigs(id, 0, sigs); printSigs(sigs); break;
    }
    return 0;
}

// Reads commands line by line until QUIT or the end of the input.
void controlRoom() {
    char line[101], words[8][102];
    int id = 0, idSet = 0, quit = 0;
    while (!quit && cin.getline(line, 101)) {
        int nw = splitWords(line, words, 8);
        if (nw == 0) continue;
        cout << ">> " << line << endl;
        toUpperStr(words[0]);
        quit = dispatch(words, nw, id, idSet);
    }
}

int main() {
    cout << "KAREZ-26 by " << NAME << ", CMS ID " << CMSID << endl;
    controlRoom();
    return 0;
}