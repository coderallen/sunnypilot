#include "car.h"

namespace {
#define DIM 9
#define EDIM 9
#define MEDIM 9
typedef void (*Hfun)(double *, double *, double *);

double rotational_inertia;

void set_rotational_inertia(double x){ rotational_inertia = x;}

double center_to_front;

void set_center_to_front(double x){ center_to_front = x;}

double center_to_rear;

void set_center_to_rear(double x){ center_to_rear = x;}

double stiffness_front;

void set_stiffness_front(double x){ stiffness_front = x;}

double stiffness_rear;

void set_stiffness_rear(double x){ stiffness_rear = x;}
const static double MAHA_THRESH_25 = 3.8414588206941227;
const static double MAHA_THRESH_24 = 5.991464547107981;
const static double MAHA_THRESH_30 = 3.8414588206941227;
const static double MAHA_THRESH_26 = 3.8414588206941227;
const static double MAHA_THRESH_27 = 3.8414588206941227;
const static double MAHA_THRESH_29 = 3.8414588206941227;
const static double MAHA_THRESH_28 = 3.8414588206941227;
const static double MAHA_THRESH_31 = 3.8414588206941227;

/******************************************************************************
 *                      Code generated with SymPy 1.14.0                      *
 *                                                                            *
 *              See http://www.sympy.org/ for more information.               *
 *                                                                            *
 *                         This file is part of 'ekf'                         *
 ******************************************************************************/
void err_fun(double *nom_x, double *delta_x, double *out_7119436666342758383) {
   out_7119436666342758383[0] = delta_x[0] + nom_x[0];
   out_7119436666342758383[1] = delta_x[1] + nom_x[1];
   out_7119436666342758383[2] = delta_x[2] + nom_x[2];
   out_7119436666342758383[3] = delta_x[3] + nom_x[3];
   out_7119436666342758383[4] = delta_x[4] + nom_x[4];
   out_7119436666342758383[5] = delta_x[5] + nom_x[5];
   out_7119436666342758383[6] = delta_x[6] + nom_x[6];
   out_7119436666342758383[7] = delta_x[7] + nom_x[7];
   out_7119436666342758383[8] = delta_x[8] + nom_x[8];
}
void inv_err_fun(double *nom_x, double *true_x, double *out_3249327872718622309) {
   out_3249327872718622309[0] = -nom_x[0] + true_x[0];
   out_3249327872718622309[1] = -nom_x[1] + true_x[1];
   out_3249327872718622309[2] = -nom_x[2] + true_x[2];
   out_3249327872718622309[3] = -nom_x[3] + true_x[3];
   out_3249327872718622309[4] = -nom_x[4] + true_x[4];
   out_3249327872718622309[5] = -nom_x[5] + true_x[5];
   out_3249327872718622309[6] = -nom_x[6] + true_x[6];
   out_3249327872718622309[7] = -nom_x[7] + true_x[7];
   out_3249327872718622309[8] = -nom_x[8] + true_x[8];
}
void H_mod_fun(double *state, double *out_5691979421073740747) {
   out_5691979421073740747[0] = 1.0;
   out_5691979421073740747[1] = 0.0;
   out_5691979421073740747[2] = 0.0;
   out_5691979421073740747[3] = 0.0;
   out_5691979421073740747[4] = 0.0;
   out_5691979421073740747[5] = 0.0;
   out_5691979421073740747[6] = 0.0;
   out_5691979421073740747[7] = 0.0;
   out_5691979421073740747[8] = 0.0;
   out_5691979421073740747[9] = 0.0;
   out_5691979421073740747[10] = 1.0;
   out_5691979421073740747[11] = 0.0;
   out_5691979421073740747[12] = 0.0;
   out_5691979421073740747[13] = 0.0;
   out_5691979421073740747[14] = 0.0;
   out_5691979421073740747[15] = 0.0;
   out_5691979421073740747[16] = 0.0;
   out_5691979421073740747[17] = 0.0;
   out_5691979421073740747[18] = 0.0;
   out_5691979421073740747[19] = 0.0;
   out_5691979421073740747[20] = 1.0;
   out_5691979421073740747[21] = 0.0;
   out_5691979421073740747[22] = 0.0;
   out_5691979421073740747[23] = 0.0;
   out_5691979421073740747[24] = 0.0;
   out_5691979421073740747[25] = 0.0;
   out_5691979421073740747[26] = 0.0;
   out_5691979421073740747[27] = 0.0;
   out_5691979421073740747[28] = 0.0;
   out_5691979421073740747[29] = 0.0;
   out_5691979421073740747[30] = 1.0;
   out_5691979421073740747[31] = 0.0;
   out_5691979421073740747[32] = 0.0;
   out_5691979421073740747[33] = 0.0;
   out_5691979421073740747[34] = 0.0;
   out_5691979421073740747[35] = 0.0;
   out_5691979421073740747[36] = 0.0;
   out_5691979421073740747[37] = 0.0;
   out_5691979421073740747[38] = 0.0;
   out_5691979421073740747[39] = 0.0;
   out_5691979421073740747[40] = 1.0;
   out_5691979421073740747[41] = 0.0;
   out_5691979421073740747[42] = 0.0;
   out_5691979421073740747[43] = 0.0;
   out_5691979421073740747[44] = 0.0;
   out_5691979421073740747[45] = 0.0;
   out_5691979421073740747[46] = 0.0;
   out_5691979421073740747[47] = 0.0;
   out_5691979421073740747[48] = 0.0;
   out_5691979421073740747[49] = 0.0;
   out_5691979421073740747[50] = 1.0;
   out_5691979421073740747[51] = 0.0;
   out_5691979421073740747[52] = 0.0;
   out_5691979421073740747[53] = 0.0;
   out_5691979421073740747[54] = 0.0;
   out_5691979421073740747[55] = 0.0;
   out_5691979421073740747[56] = 0.0;
   out_5691979421073740747[57] = 0.0;
   out_5691979421073740747[58] = 0.0;
   out_5691979421073740747[59] = 0.0;
   out_5691979421073740747[60] = 1.0;
   out_5691979421073740747[61] = 0.0;
   out_5691979421073740747[62] = 0.0;
   out_5691979421073740747[63] = 0.0;
   out_5691979421073740747[64] = 0.0;
   out_5691979421073740747[65] = 0.0;
   out_5691979421073740747[66] = 0.0;
   out_5691979421073740747[67] = 0.0;
   out_5691979421073740747[68] = 0.0;
   out_5691979421073740747[69] = 0.0;
   out_5691979421073740747[70] = 1.0;
   out_5691979421073740747[71] = 0.0;
   out_5691979421073740747[72] = 0.0;
   out_5691979421073740747[73] = 0.0;
   out_5691979421073740747[74] = 0.0;
   out_5691979421073740747[75] = 0.0;
   out_5691979421073740747[76] = 0.0;
   out_5691979421073740747[77] = 0.0;
   out_5691979421073740747[78] = 0.0;
   out_5691979421073740747[79] = 0.0;
   out_5691979421073740747[80] = 1.0;
}
void f_fun(double *state, double dt, double *out_3145090901158242747) {
   out_3145090901158242747[0] = state[0];
   out_3145090901158242747[1] = state[1];
   out_3145090901158242747[2] = state[2];
   out_3145090901158242747[3] = state[3];
   out_3145090901158242747[4] = state[4];
   out_3145090901158242747[5] = dt*(stiffness_front*(-state[2] - state[3] + state[7])*state[0]/state[1] + (-stiffness_front*state[0] - stiffness_rear*state[0])*state[5]/state[4] + ((-center_to_front*stiffness_front*state[0] + center_to_rear*stiffness_rear*state[0])/state[4] - state[4])*state[6] - 9.8100000000000005*state[8]) + state[5];
   out_3145090901158242747[6] = dt*(center_to_front*stiffness_front*(-state[2] - state[3] + state[7])*state[0]/(rotational_inertia*state[1]) + (-center_to_front*stiffness_front*state[0] + center_to_rear*stiffness_rear*state[0])*state[5]/(rotational_inertia*state[4]) + (-pow(center_to_front, 2)*stiffness_front*state[0] - pow(center_to_rear, 2)*stiffness_rear*state[0])*state[6]/(rotational_inertia*state[4])) + state[6];
   out_3145090901158242747[7] = state[7];
   out_3145090901158242747[8] = state[8];
}
void F_fun(double *state, double dt, double *out_6613839638210403431) {
   out_6613839638210403431[0] = 1;
   out_6613839638210403431[1] = 0;
   out_6613839638210403431[2] = 0;
   out_6613839638210403431[3] = 0;
   out_6613839638210403431[4] = 0;
   out_6613839638210403431[5] = 0;
   out_6613839638210403431[6] = 0;
   out_6613839638210403431[7] = 0;
   out_6613839638210403431[8] = 0;
   out_6613839638210403431[9] = 0;
   out_6613839638210403431[10] = 1;
   out_6613839638210403431[11] = 0;
   out_6613839638210403431[12] = 0;
   out_6613839638210403431[13] = 0;
   out_6613839638210403431[14] = 0;
   out_6613839638210403431[15] = 0;
   out_6613839638210403431[16] = 0;
   out_6613839638210403431[17] = 0;
   out_6613839638210403431[18] = 0;
   out_6613839638210403431[19] = 0;
   out_6613839638210403431[20] = 1;
   out_6613839638210403431[21] = 0;
   out_6613839638210403431[22] = 0;
   out_6613839638210403431[23] = 0;
   out_6613839638210403431[24] = 0;
   out_6613839638210403431[25] = 0;
   out_6613839638210403431[26] = 0;
   out_6613839638210403431[27] = 0;
   out_6613839638210403431[28] = 0;
   out_6613839638210403431[29] = 0;
   out_6613839638210403431[30] = 1;
   out_6613839638210403431[31] = 0;
   out_6613839638210403431[32] = 0;
   out_6613839638210403431[33] = 0;
   out_6613839638210403431[34] = 0;
   out_6613839638210403431[35] = 0;
   out_6613839638210403431[36] = 0;
   out_6613839638210403431[37] = 0;
   out_6613839638210403431[38] = 0;
   out_6613839638210403431[39] = 0;
   out_6613839638210403431[40] = 1;
   out_6613839638210403431[41] = 0;
   out_6613839638210403431[42] = 0;
   out_6613839638210403431[43] = 0;
   out_6613839638210403431[44] = 0;
   out_6613839638210403431[45] = dt*(stiffness_front*(-state[2] - state[3] + state[7])/state[1] + (-stiffness_front - stiffness_rear)*state[5]/state[4] + (-center_to_front*stiffness_front + center_to_rear*stiffness_rear)*state[6]/state[4]);
   out_6613839638210403431[46] = -dt*stiffness_front*(-state[2] - state[3] + state[7])*state[0]/pow(state[1], 2);
   out_6613839638210403431[47] = -dt*stiffness_front*state[0]/state[1];
   out_6613839638210403431[48] = -dt*stiffness_front*state[0]/state[1];
   out_6613839638210403431[49] = dt*(-(-stiffness_front*state[0] - stiffness_rear*state[0])*state[5]/pow(state[4], 2) + (-(-center_to_front*stiffness_front*state[0] + center_to_rear*stiffness_rear*state[0])/pow(state[4], 2) - 1)*state[6]);
   out_6613839638210403431[50] = dt*(-stiffness_front*state[0] - stiffness_rear*state[0])/state[4] + 1;
   out_6613839638210403431[51] = dt*((-center_to_front*stiffness_front*state[0] + center_to_rear*stiffness_rear*state[0])/state[4] - state[4]);
   out_6613839638210403431[52] = dt*stiffness_front*state[0]/state[1];
   out_6613839638210403431[53] = -9.8100000000000005*dt;
   out_6613839638210403431[54] = dt*(center_to_front*stiffness_front*(-state[2] - state[3] + state[7])/(rotational_inertia*state[1]) + (-center_to_front*stiffness_front + center_to_rear*stiffness_rear)*state[5]/(rotational_inertia*state[4]) + (-pow(center_to_front, 2)*stiffness_front - pow(center_to_rear, 2)*stiffness_rear)*state[6]/(rotational_inertia*state[4]));
   out_6613839638210403431[55] = -center_to_front*dt*stiffness_front*(-state[2] - state[3] + state[7])*state[0]/(rotational_inertia*pow(state[1], 2));
   out_6613839638210403431[56] = -center_to_front*dt*stiffness_front*state[0]/(rotational_inertia*state[1]);
   out_6613839638210403431[57] = -center_to_front*dt*stiffness_front*state[0]/(rotational_inertia*state[1]);
   out_6613839638210403431[58] = dt*(-(-center_to_front*stiffness_front*state[0] + center_to_rear*stiffness_rear*state[0])*state[5]/(rotational_inertia*pow(state[4], 2)) - (-pow(center_to_front, 2)*stiffness_front*state[0] - pow(center_to_rear, 2)*stiffness_rear*state[0])*state[6]/(rotational_inertia*pow(state[4], 2)));
   out_6613839638210403431[59] = dt*(-center_to_front*stiffness_front*state[0] + center_to_rear*stiffness_rear*state[0])/(rotational_inertia*state[4]);
   out_6613839638210403431[60] = dt*(-pow(center_to_front, 2)*stiffness_front*state[0] - pow(center_to_rear, 2)*stiffness_rear*state[0])/(rotational_inertia*state[4]) + 1;
   out_6613839638210403431[61] = center_to_front*dt*stiffness_front*state[0]/(rotational_inertia*state[1]);
   out_6613839638210403431[62] = 0;
   out_6613839638210403431[63] = 0;
   out_6613839638210403431[64] = 0;
   out_6613839638210403431[65] = 0;
   out_6613839638210403431[66] = 0;
   out_6613839638210403431[67] = 0;
   out_6613839638210403431[68] = 0;
   out_6613839638210403431[69] = 0;
   out_6613839638210403431[70] = 1;
   out_6613839638210403431[71] = 0;
   out_6613839638210403431[72] = 0;
   out_6613839638210403431[73] = 0;
   out_6613839638210403431[74] = 0;
   out_6613839638210403431[75] = 0;
   out_6613839638210403431[76] = 0;
   out_6613839638210403431[77] = 0;
   out_6613839638210403431[78] = 0;
   out_6613839638210403431[79] = 0;
   out_6613839638210403431[80] = 1;
}
void h_25(double *state, double *unused, double *out_9174772582558398498) {
   out_9174772582558398498[0] = state[6];
}
void H_25(double *state, double *unused, double *out_9215028059719105895) {
   out_9215028059719105895[0] = 0;
   out_9215028059719105895[1] = 0;
   out_9215028059719105895[2] = 0;
   out_9215028059719105895[3] = 0;
   out_9215028059719105895[4] = 0;
   out_9215028059719105895[5] = 0;
   out_9215028059719105895[6] = 1;
   out_9215028059719105895[7] = 0;
   out_9215028059719105895[8] = 0;
}
void h_24(double *state, double *unused, double *out_8464288250507234329) {
   out_8464288250507234329[0] = state[4];
   out_8464288250507234329[1] = state[5];
}
void H_24(double *state, double *unused, double *out_8835070709636586226) {
   out_8835070709636586226[0] = 0;
   out_8835070709636586226[1] = 0;
   out_8835070709636586226[2] = 0;
   out_8835070709636586226[3] = 0;
   out_8835070709636586226[4] = 1;
   out_8835070709636586226[5] = 0;
   out_8835070709636586226[6] = 0;
   out_8835070709636586226[7] = 0;
   out_8835070709636586226[8] = 0;
   out_8835070709636586226[9] = 0;
   out_8835070709636586226[10] = 0;
   out_8835070709636586226[11] = 0;
   out_8835070709636586226[12] = 0;
   out_8835070709636586226[13] = 0;
   out_8835070709636586226[14] = 1;
   out_8835070709636586226[15] = 0;
   out_8835070709636586226[16] = 0;
   out_8835070709636586226[17] = 0;
}
void h_30(double *state, double *unused, double *out_1390698840397103933) {
   out_1390698840397103933[0] = state[4];
}
void H_30(double *state, double *unused, double *out_6696695101211857268) {
   out_6696695101211857268[0] = 0;
   out_6696695101211857268[1] = 0;
   out_6696695101211857268[2] = 0;
   out_6696695101211857268[3] = 0;
   out_6696695101211857268[4] = 1;
   out_6696695101211857268[5] = 0;
   out_6696695101211857268[6] = 0;
   out_6696695101211857268[7] = 0;
   out_6696695101211857268[8] = 0;
}
void h_26(double *state, double *unused, double *out_3571681157284189299) {
   out_3571681157284189299[0] = state[7];
}
void H_26(double *state, double *unused, double *out_5910502089958305294) {
   out_5910502089958305294[0] = 0;
   out_5910502089958305294[1] = 0;
   out_5910502089958305294[2] = 0;
   out_5910502089958305294[3] = 0;
   out_5910502089958305294[4] = 0;
   out_5910502089958305294[5] = 0;
   out_5910502089958305294[6] = 0;
   out_5910502089958305294[7] = 1;
   out_5910502089958305294[8] = 0;
}
void h_27(double *state, double *unused, double *out_3689688551217566043) {
   out_3689688551217566043[0] = state[3];
}
void H_27(double *state, double *unused, double *out_4473101030027914051) {
   out_4473101030027914051[0] = 0;
   out_4473101030027914051[1] = 0;
   out_4473101030027914051[2] = 0;
   out_4473101030027914051[3] = 1;
   out_4473101030027914051[4] = 0;
   out_4473101030027914051[5] = 0;
   out_4473101030027914051[6] = 0;
   out_4473101030027914051[7] = 0;
   out_4473101030027914051[8] = 0;
}
void h_29(double *state, double *unused, double *out_8393461544190169712) {
   out_8393461544190169712[0] = state[1];
}
void H_29(double *state, double *unused, double *out_6186463756897465084) {
   out_6186463756897465084[0] = 0;
   out_6186463756897465084[1] = 1;
   out_6186463756897465084[2] = 0;
   out_6186463756897465084[3] = 0;
   out_6186463756897465084[4] = 0;
   out_6186463756897465084[5] = 0;
   out_6186463756897465084[6] = 0;
   out_6186463756897465084[7] = 0;
   out_6186463756897465084[8] = 0;
}
void h_28(double *state, double *unused, double *out_8691361818878411688) {
   out_8691361818878411688[0] = state[0];
}
void H_28(double *state, double *unused, double *out_7177881299742555958) {
   out_7177881299742555958[0] = 1;
   out_7177881299742555958[1] = 0;
   out_7177881299742555958[2] = 0;
   out_7177881299742555958[3] = 0;
   out_7177881299742555958[4] = 0;
   out_7177881299742555958[5] = 0;
   out_7177881299742555958[6] = 0;
   out_7177881299742555958[7] = 0;
   out_7177881299742555958[8] = 0;
}
void h_31(double *state, double *unused, double *out_6227046592202913537) {
   out_6227046592202913537[0] = state[8];
}
void H_31(double *state, double *unused, double *out_2138352809207288642) {
   out_2138352809207288642[0] = 0;
   out_2138352809207288642[1] = 0;
   out_2138352809207288642[2] = 0;
   out_2138352809207288642[3] = 0;
   out_2138352809207288642[4] = 0;
   out_2138352809207288642[5] = 0;
   out_2138352809207288642[6] = 0;
   out_2138352809207288642[7] = 0;
   out_2138352809207288642[8] = 1;
}
#include <eigen3/Eigen/Dense>
#include <iostream>

typedef Eigen::Matrix<double, DIM, DIM, Eigen::RowMajor> DDM;
typedef Eigen::Matrix<double, EDIM, EDIM, Eigen::RowMajor> EEM;
typedef Eigen::Matrix<double, DIM, EDIM, Eigen::RowMajor> DEM;

void predict(double *in_x, double *in_P, double *in_Q, double dt) {
  typedef Eigen::Matrix<double, MEDIM, MEDIM, Eigen::RowMajor> RRM;

  double nx[DIM] = {0};
  double in_F[EDIM*EDIM] = {0};

  // functions from sympy
  f_fun(in_x, dt, nx);
  F_fun(in_x, dt, in_F);


  EEM F(in_F);
  EEM P(in_P);
  EEM Q(in_Q);

  RRM F_main = F.topLeftCorner(MEDIM, MEDIM);
  P.topLeftCorner(MEDIM, MEDIM) = (F_main * P.topLeftCorner(MEDIM, MEDIM)) * F_main.transpose();
  P.topRightCorner(MEDIM, EDIM - MEDIM) = F_main * P.topRightCorner(MEDIM, EDIM - MEDIM);
  P.bottomLeftCorner(EDIM - MEDIM, MEDIM) = P.bottomLeftCorner(EDIM - MEDIM, MEDIM) * F_main.transpose();

  P = P + dt*Q;

  // copy out state
  memcpy(in_x, nx, DIM * sizeof(double));
  memcpy(in_P, P.data(), EDIM * EDIM * sizeof(double));
}

// note: extra_args dim only correct when null space projecting
// otherwise 1
template <int ZDIM, int EADIM, bool MAHA_TEST>
void update(double *in_x, double *in_P, Hfun h_fun, Hfun H_fun, Hfun Hea_fun, double *in_z, double *in_R, double *in_ea, double MAHA_THRESHOLD) {
  typedef Eigen::Matrix<double, ZDIM, ZDIM, Eigen::RowMajor> ZZM;
  typedef Eigen::Matrix<double, ZDIM, DIM, Eigen::RowMajor> ZDM;
  typedef Eigen::Matrix<double, Eigen::Dynamic, EDIM, Eigen::RowMajor> XEM;
  //typedef Eigen::Matrix<double, EDIM, ZDIM, Eigen::RowMajor> EZM;
  typedef Eigen::Matrix<double, Eigen::Dynamic, 1> X1M;
  typedef Eigen::Matrix<double, Eigen::Dynamic, Eigen::Dynamic, Eigen::RowMajor> XXM;

  double in_hx[ZDIM] = {0};
  double in_H[ZDIM * DIM] = {0};
  double in_H_mod[EDIM * DIM] = {0};
  double delta_x[EDIM] = {0};
  double x_new[DIM] = {0};


  // state x, P
  Eigen::Matrix<double, ZDIM, 1> z(in_z);
  EEM P(in_P);
  ZZM pre_R(in_R);

  // functions from sympy
  h_fun(in_x, in_ea, in_hx);
  H_fun(in_x, in_ea, in_H);
  ZDM pre_H(in_H);

  // get y (y = z - hx)
  Eigen::Matrix<double, ZDIM, 1> pre_y(in_hx); pre_y = z - pre_y;
  X1M y; XXM H; XXM R;
  if (Hea_fun){
    typedef Eigen::Matrix<double, ZDIM, EADIM, Eigen::RowMajor> ZAM;
    double in_Hea[ZDIM * EADIM] = {0};
    Hea_fun(in_x, in_ea, in_Hea);
    ZAM Hea(in_Hea);
    XXM A = Hea.transpose().fullPivLu().kernel();


    y = A.transpose() * pre_y;
    H = A.transpose() * pre_H;
    R = A.transpose() * pre_R * A;
  } else {
    y = pre_y;
    H = pre_H;
    R = pre_R;
  }
  // get modified H
  H_mod_fun(in_x, in_H_mod);
  DEM H_mod(in_H_mod);
  XEM H_err = H * H_mod;

  // Do mahalobis distance test
  if (MAHA_TEST){
    XXM a = (H_err * P * H_err.transpose() + R).inverse();
    double maha_dist = y.transpose() * a * y;
    if (maha_dist > MAHA_THRESHOLD){
      R = 1.0e16 * R;
    }
  }

  // Outlier resilient weighting
  double weight = 1;//(1.5)/(1 + y.squaredNorm()/R.sum());

  // kalman gains and I_KH
  XXM S = ((H_err * P) * H_err.transpose()) + R/weight;
  XEM KT = S.fullPivLu().solve(H_err * P.transpose());
  //EZM K = KT.transpose(); TODO: WHY DOES THIS NOT COMPILE?
  //EZM K = S.fullPivLu().solve(H_err * P.transpose()).transpose();
  //std::cout << "Here is the matrix rot:\n" << K << std::endl;
  EEM I_KH = Eigen::Matrix<double, EDIM, EDIM>::Identity() - (KT.transpose() * H_err);

  // update state by injecting dx
  Eigen::Matrix<double, EDIM, 1> dx(delta_x);
  dx  = (KT.transpose() * y);
  memcpy(delta_x, dx.data(), EDIM * sizeof(double));
  err_fun(in_x, delta_x, x_new);
  Eigen::Matrix<double, DIM, 1> x(x_new);

  // update cov
  P = ((I_KH * P) * I_KH.transpose()) + ((KT.transpose() * R) * KT);

  // copy out state
  memcpy(in_x, x.data(), DIM * sizeof(double));
  memcpy(in_P, P.data(), EDIM * EDIM * sizeof(double));
  memcpy(in_z, y.data(), y.rows() * sizeof(double));
}




}
extern "C" {

void car_update_25(double *in_x, double *in_P, double *in_z, double *in_R, double *in_ea) {
  update<1, 3, 0>(in_x, in_P, h_25, H_25, NULL, in_z, in_R, in_ea, MAHA_THRESH_25);
}
void car_update_24(double *in_x, double *in_P, double *in_z, double *in_R, double *in_ea) {
  update<2, 3, 0>(in_x, in_P, h_24, H_24, NULL, in_z, in_R, in_ea, MAHA_THRESH_24);
}
void car_update_30(double *in_x, double *in_P, double *in_z, double *in_R, double *in_ea) {
  update<1, 3, 0>(in_x, in_P, h_30, H_30, NULL, in_z, in_R, in_ea, MAHA_THRESH_30);
}
void car_update_26(double *in_x, double *in_P, double *in_z, double *in_R, double *in_ea) {
  update<1, 3, 0>(in_x, in_P, h_26, H_26, NULL, in_z, in_R, in_ea, MAHA_THRESH_26);
}
void car_update_27(double *in_x, double *in_P, double *in_z, double *in_R, double *in_ea) {
  update<1, 3, 0>(in_x, in_P, h_27, H_27, NULL, in_z, in_R, in_ea, MAHA_THRESH_27);
}
void car_update_29(double *in_x, double *in_P, double *in_z, double *in_R, double *in_ea) {
  update<1, 3, 0>(in_x, in_P, h_29, H_29, NULL, in_z, in_R, in_ea, MAHA_THRESH_29);
}
void car_update_28(double *in_x, double *in_P, double *in_z, double *in_R, double *in_ea) {
  update<1, 3, 0>(in_x, in_P, h_28, H_28, NULL, in_z, in_R, in_ea, MAHA_THRESH_28);
}
void car_update_31(double *in_x, double *in_P, double *in_z, double *in_R, double *in_ea) {
  update<1, 3, 0>(in_x, in_P, h_31, H_31, NULL, in_z, in_R, in_ea, MAHA_THRESH_31);
}
void car_err_fun(double *nom_x, double *delta_x, double *out_7119436666342758383) {
  err_fun(nom_x, delta_x, out_7119436666342758383);
}
void car_inv_err_fun(double *nom_x, double *true_x, double *out_3249327872718622309) {
  inv_err_fun(nom_x, true_x, out_3249327872718622309);
}
void car_H_mod_fun(double *state, double *out_5691979421073740747) {
  H_mod_fun(state, out_5691979421073740747);
}
void car_f_fun(double *state, double dt, double *out_3145090901158242747) {
  f_fun(state,  dt, out_3145090901158242747);
}
void car_F_fun(double *state, double dt, double *out_6613839638210403431) {
  F_fun(state,  dt, out_6613839638210403431);
}
void car_h_25(double *state, double *unused, double *out_9174772582558398498) {
  h_25(state, unused, out_9174772582558398498);
}
void car_H_25(double *state, double *unused, double *out_9215028059719105895) {
  H_25(state, unused, out_9215028059719105895);
}
void car_h_24(double *state, double *unused, double *out_8464288250507234329) {
  h_24(state, unused, out_8464288250507234329);
}
void car_H_24(double *state, double *unused, double *out_8835070709636586226) {
  H_24(state, unused, out_8835070709636586226);
}
void car_h_30(double *state, double *unused, double *out_1390698840397103933) {
  h_30(state, unused, out_1390698840397103933);
}
void car_H_30(double *state, double *unused, double *out_6696695101211857268) {
  H_30(state, unused, out_6696695101211857268);
}
void car_h_26(double *state, double *unused, double *out_3571681157284189299) {
  h_26(state, unused, out_3571681157284189299);
}
void car_H_26(double *state, double *unused, double *out_5910502089958305294) {
  H_26(state, unused, out_5910502089958305294);
}
void car_h_27(double *state, double *unused, double *out_3689688551217566043) {
  h_27(state, unused, out_3689688551217566043);
}
void car_H_27(double *state, double *unused, double *out_4473101030027914051) {
  H_27(state, unused, out_4473101030027914051);
}
void car_h_29(double *state, double *unused, double *out_8393461544190169712) {
  h_29(state, unused, out_8393461544190169712);
}
void car_H_29(double *state, double *unused, double *out_6186463756897465084) {
  H_29(state, unused, out_6186463756897465084);
}
void car_h_28(double *state, double *unused, double *out_8691361818878411688) {
  h_28(state, unused, out_8691361818878411688);
}
void car_H_28(double *state, double *unused, double *out_7177881299742555958) {
  H_28(state, unused, out_7177881299742555958);
}
void car_h_31(double *state, double *unused, double *out_6227046592202913537) {
  h_31(state, unused, out_6227046592202913537);
}
void car_H_31(double *state, double *unused, double *out_2138352809207288642) {
  H_31(state, unused, out_2138352809207288642);
}
void car_predict(double *in_x, double *in_P, double *in_Q, double dt) {
  predict(in_x, in_P, in_Q, dt);
}
void car_set_rotational_inertia(double x) {
  set_rotational_inertia(x);
}
void car_set_center_to_front(double x) {
  set_center_to_front(x);
}
void car_set_center_to_rear(double x) {
  set_center_to_rear(x);
}
void car_set_stiffness_front(double x) {
  set_stiffness_front(x);
}
void car_set_stiffness_rear(double x) {
  set_stiffness_rear(x);
}
}

const EKF car = {
  .name = "car",
  .kinds = { 25, 24, 30, 26, 27, 29, 28, 31 },
  .feature_kinds = {  },
  .f_fun = car_f_fun,
  .F_fun = car_F_fun,
  .err_fun = car_err_fun,
  .inv_err_fun = car_inv_err_fun,
  .H_mod_fun = car_H_mod_fun,
  .predict = car_predict,
  .hs = {
    { 25, car_h_25 },
    { 24, car_h_24 },
    { 30, car_h_30 },
    { 26, car_h_26 },
    { 27, car_h_27 },
    { 29, car_h_29 },
    { 28, car_h_28 },
    { 31, car_h_31 },
  },
  .Hs = {
    { 25, car_H_25 },
    { 24, car_H_24 },
    { 30, car_H_30 },
    { 26, car_H_26 },
    { 27, car_H_27 },
    { 29, car_H_29 },
    { 28, car_H_28 },
    { 31, car_H_31 },
  },
  .updates = {
    { 25, car_update_25 },
    { 24, car_update_24 },
    { 30, car_update_30 },
    { 26, car_update_26 },
    { 27, car_update_27 },
    { 29, car_update_29 },
    { 28, car_update_28 },
    { 31, car_update_31 },
  },
  .Hes = {
  },
  .sets = {
    { "rotational_inertia", car_set_rotational_inertia },
    { "center_to_front", car_set_center_to_front },
    { "center_to_rear", car_set_center_to_rear },
    { "stiffness_front", car_set_stiffness_front },
    { "stiffness_rear", car_set_stiffness_rear },
  },
  .extra_routines = {
  },
};

ekf_lib_init(car)
