#include <boost/math/special_functions/hypergeometric_pFq.hpp>

extern "C" int evaluate(double a, double b, double c, double z, double* value)
{
   try
   {
      *value = boost::math::hypergeometric_pFq({a, b}, {c}, z);
      return 0;
   }
   catch (const std::domain_error&)
   {
      return 1;
   }
   catch (const boost::math::evaluation_error&)
   {
      return 2;
   }
}
