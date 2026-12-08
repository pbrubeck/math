#define BOOST_MATH_USE_LODEPNG
#include <boost/math/tools/ulps_heatmap.hpp>
#include <boost/multiprecision/cpp_bin_float.hpp>
#include <iostream>

using Precise = boost::multiprecision::cpp_bin_float_50;
using Evaluation = int(double, double, double, double, double*);
using Reference = void(double, double, double, double, char*, std::size_t);

extern "C" int write_heatmap(Evaluation* before, Evaluation* after, Reference* reference,
   const char* filename, bool near_one)
{
   try
   {
      const double a = 2.25;
      const double c = 1.75;
      const auto z = [near_one](double ordinate) { return near_one ? 1 - ordinate : ordinate; };
      const auto precise = [&](const Precise& ratio, const Precise& ordinate) {
         // Use the same rounded b and z as the callable under test.
         char value[96] = {};
         reference(a, c * static_cast<double>(ratio), c, z(static_cast<double>(ordinate)), value, sizeof(value));
         return Precise(value);
      };
      const auto evaluate = [&](Evaluation* impl, double ratio, double ordinate) {
         double value;
         switch (impl(a, c * ratio, c, z(ordinate), &value))
         {
         case 1: throw std::domain_error("pFq domain error");
         case 2: throw boost::math::evaluation_error("pFq evaluation error");
         default: return value;
         }
      };
      using boost::math::tools::ulps_heatmap;
      ulps_heatmap<decltype(precise), Precise, double> heat(precise, 0.05, 1.55,
         near_one ? 1e-9 : -6.0, near_one ? 0.3 : -0.75, 120, 96, false, near_one, 4, 0.0);
      heat.add_fn([&](double x, double y) { return evaluate(before, x, y); }, "Before (develop)")
          .add_fn([&](double x, double y) { return evaluate(after, x, y); }, "After (PR 1695)")
          .title("Gauss 2F1 in double, a = 2.25, c = 1.75")
          .x_label("b/c").y_label(near_one ? "1 - z (log scale)" : "z")
          .log_scale(true).clip(1e6).write_ulps(filename);
      std::cout << heat.summary() << std::flush;
      return 0;
   }
   catch (const std::exception& e)
   {
      std::cerr << e.what() << '\n';
      return 1;
   }
}
