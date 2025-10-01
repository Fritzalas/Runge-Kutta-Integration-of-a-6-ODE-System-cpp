#include <iostream>
#include <fstream>
#include <cstdlib>
#include <string>
#include <cmath>
#include "rk3.h"
using namespace std;
void f(double& t,double* Y, double* YP){
  double x1,x2,x3,v1,v2,v3;
  x1 = Y[0]; v1 = Y[3];
  x2 = Y[1]; v2 = Y[4];
  x3 = Y[2]; v3 = Y[5];
  //Velocities:   dx_i/dt = v_i
  YP[0] = v1;
  YP[1] = v2;
  YP[2] = v3;
  //Acceleration: dv_i/dt = a_i
  YP[3] = -k2*v1;
  YP[4] = -k2*v2;
  YP[5] = -k2*v3-k1;
}
//---------------------------------
double energy(const double& t, double* Y){
  double e;
  double x1,x2,x3,v1,v2,v3;
  x1 = Y[0]; v1 = Y[3];
  x2 = Y[1]; v2 = Y[4];
  x3 = Y[2]; v3 = Y[5];
  //Kinetic   Energy:
  e  = 0.5*(v1*v1+v2*v2+v3*v3);
  //Potential Energy:
  e += k1*x3;
  
  return e;
}
