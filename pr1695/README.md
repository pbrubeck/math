# Gauss 2F1 ULP heatmaps for Boost.Math #1695

Both panels use 120 × 96 pixel centres and the same logarithmic absolute-ULP scale. The reference is mpmath 1.3.0 at 70 decimal digits evaluated at the same binary64 inputs. The heatmaps use Boost.Math's `ulps_heatmap` with lodepng.

- Before uses Boost.Math `b6dbce6ef3`.
- After uses Boost.Math `a9a6638703`.

Compile the two evaluators and the heatmap driver with GCC 11, substituting the paths to the relevant checkouts.

```sh
g++ -std=c++14 -O2 -shared -fPIC -DBOOST_MATH_STANDALONE -I "$before/include" evaluate.cpp -o before.so
g++ -std=c++14 -O2 -shared -fPIC -DBOOST_MATH_STANDALONE -I "$after/include" evaluate.cpp -o after.so
g++ -std=c++17 -O2 -shared -fPIC -pthread -I "$after/include" -I "$boost" -I "$lodepng" \
    heatmap.cpp "$lodepng/lodepng.cpp" -o heatmap.so
python plot.py . .
```

The PNGs rasterize the generated SVGs at twice their original dimensions.
