#include <stdio.h>

/**
 * This Example for QuakeIII Game sheifting in floating Point 
 * 
*/
float quake_rsqrt(float number)
{
  long i;
  float x2, y;
  const float threehalfs = 1.5F;

  x2 = number * 0.5F;
  y  = number;
  i  = * ( long * ) &y;                       // evil floating point bit level hacking
  i  = 0x5f3759df - ( i >> 1 );               // what the fuck?
  y  = * ( float * ) &i;
  y  = y * ( threehalfs - ( x2 * y * y ) );   // 1st iteration
  // y  = y * ( threehalfs - ( x2 * y * y ) );   // 2nd iteration, this can be removed

  return y;
}

/**
 * Done useing unions 
 * 
 * 
 */

typedef union
{
    float f;
    unsigned int i;
}FloatInUnion;

float union_rsqrt(float number)
{
  FloatInUnion conv;
  float x2 ;
  const float threehalfs = 1.5F;

  x2 = number * 0.5F;
  conv.f  = number;
 // We didn't needed any evil pointer Tricks :)))) Unions saves the day
  conv.i  = 0x5f3759df - ( conv.i >> 1 );             
  //Switching back to the float Represntation
  conv.f = conv.f *(threehalfs - (x2*conv.f*conv.f));

  return conv.f;
}

 

int main(){

    FloatInUnion fi;

    fi.f = 5.5;


    printf("This is the output form Union logic: %f\n",union_rsqrt(5.5));
    printf("This is the output for QaukeIII Developer Algo: %f",quake_rsqrt(5.5));
    return 0;
}