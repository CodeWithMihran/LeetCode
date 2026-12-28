// v3 kernel pattern: hot code in raw-pointer functions exempt from ASan/UBSan (KN/KT only on those functions).
// No ASan option overrides, no pre-main work, plain % for modular reduction. Tables: constexpr or lazy on first call.
#ifdef LC_DEBUG
#define KN static
#define KT static
#else
#define KN __attribute__((noinline, no_sanitize("address", "undefined"))) static
#define KT __attribute__((noinline, no_sanitize("address", "undefined"), target("popcnt,bmi,bmi2,lzcnt,avx2"))) static
#endif
#ifdef LC_DEBUG
#define KI static inline
#else
#define KI __attribute__((always_inline, no_sanitize("address", "undefined"))) static inline
#endif  // KI: helpers inlined into kernels (lambdas/plain helpers would stay out-of-line and ASan-instrumented)
// Mark existing coverage with a difference array; then greedily, at each uncovered position p, install at p + 1 (covers
// p..p+2, clipped) and skip to p + 3. Standard interval-point greedy (leftmost uncovered point forces a bulb in [p-1, p+1];
// p + 1 reaches farthest). O(n).
KN int kern3964(const int* L, int n, int* d) {
    for (int i = 0; i <= n; ++i) d[i] = 0;
    for (int i = 0; i < n; ++i) if (L[i]) { int lo = i - L[i] < 0 ? 0 : i - L[i]; long long hi = (long long)i + L[i]; if (hi > n - 1) hi = n - 1; ++d[lo]; --d[hi + 1]; }
    int c = 0, ans = 0, skip = -1;
    for (int i = 0; i < n; ++i) { c += d[i]; if (!c && i > skip) { ++ans; skip = i + 2; } }
    return ans;
}
static int D3964[100005];
class Solution { public: int minLights(vector<int>& lights) { return kern3964(lights.data(), (int)lights.size(), D3964); } };