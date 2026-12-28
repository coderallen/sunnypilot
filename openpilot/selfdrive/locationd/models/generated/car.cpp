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
void err_fun(double *nom_x, double *delta_x, double *out_2585319575638778837) {
   out_2585319575638778837[0] = delta_x[0] + nom_x[0];
   out_2585319575638778837[1] = delta_x[1] + nom_x[1];
   out_2585319575638778837[2] = delta_x[2] + nom_x[2];
   out_2585319575638778837[3] = delta_x[3] + nom_x[3];
   out_2585319575638778837[4] = delta_x[4] + nom_x[4];
   out_2585319575638778837[5] = delta_x[5] + nom_x[5];
   out_2585319575638778837[6] = delta_x[6] + nom_x[6];
   out_2585319575638778837[7] = delta_x[7] + nom_x[7];
   out_2585319575638778837[8] = delta_x[8] + nom_x[8];
}
void inv_err_fun(double *nom_x, double *true_x, double *out_6229340428750105677) {
   out_6229340428750105677[0] = -nom_x[0] + true_x[0];
   out_6229340428750105677[1] = -nom_x[1] + true_x[1];
   out_6229340428750105677[2] = -nom_x[2] + true_x[2];
   out_6229340428750105677[3] = -nom_x[3] + true_x[3];
   out_6229340428750105677[4] = -nom_x[4] + true_x[4];
   out_6229340428750105677[5] = -nom_x[5] + true_x[5];
   out_6229340428750105677[6] = -nom_x[6] + true_x[6];
   out_6229340428750105677[7] = -nom_x[7] + true_x[7];
   out_6229340428750105677[8] = -nom_x[8] + true_x[8];
}
void H_mod_fun(double *state, double *out_5970172216795139044) {
   out_5970172216795139044[0] = 1.0;
   out_5970172216795139044[1] = 0.0;
   out_5970172216795139044[2] = 0.0;
   out_5970172216795139044[3] = 0.0;
   out_5970172216795139044[4] = 0.0;
   out_5970172216795139044[5] = 0.0;
   out_5970172216795139044[6] = 0.0;
   out_5970172216795139044[7] = 0.0;
   out_5970172216795139044[8] = 0.0;
   out_5970172216795139044[9] = 0.0;
   out_5970172216795139044[10] = 1.0;
   out_5970172216795139044[11] = 0.0;
   out_5970172216795139044[12] = 0.0;
   out_5970172216795139044[13] = 0.0;
   out_5970172216795139044[14] = 0.0;
   out_5970172216795139044[15] = 0.0;
   out_5970172216795139044[16] = 0.0;
   out_5970172216795139044[17] = 0.0;
   out_5970172216795139044[18] = 0.0;
   out_5970172216795139044[19] = 0.0;
   out_5970172216795139044[20] = 1.0;
   out_5970172216795139044[21] = 0.0;
   out_5970172216795139044[22] = 0.0;
   out_5970172216795139044[23] = 0.0;
   out_5970172216795139044[24] = 0.0;
   out_5970172216795139044[25] = 0.0;
   out_5970172216795139044[26] = 0.0;
   out_5970172216795139044[27] = 0.0;
   out_5970172216795139044[28] = 0.0;
   out_5970172216795139044[29] = 0.0;
   out_5970172216795139044[30] = 1.0;
   out_5970172216795139044[31] = 0.0;
   out_5970172216795139044[32] = 0.0;
   out_5970172216795139044[33] = 0.0;
   out_5970172216795139044[34] = 0.0;
   out_5970172216795139044[35] = 0.0;
   out_5970172216795139044[36] = 0.0;
   out_5970172216795139044[37] = 0.0;
   out_5970172216795139044[38] = 0.0;
   out_5970172216795139044[39] = 0.0;
   out_5970172216795139044[40] = 1.0;
   out_5970172216795139044[41] = 0.0;
   out_5970172216795139044[42] = 0.0;
   out_5970172216795139044[43] = 0.0;
   out_5970172216795139044[44] = 0.0;
   out_5970172216795139044[45] = 0.0;
   out_5970172216795139044[46] = 0.0;
   out_5970172216795139044[47] = 0.0;
   out_5970172216795139044[48] = 0.0;
   out_5970172216795139044[49] = 0.0;
   out_5970172216795139044[50] = 1.0;
   out_5970172216795139044[51] = 0.0;
   out_5970172216795139044[52] = 0.0;
   out_5970172216795139044[53] = 0.0;
   out_5970172216795139044[54] = 0.0;
   out_5970172216795139044[55] = 0.0;
   out_5970172216795139044[56] = 0.0;
   out_5970172216795139044[57] = 0.0;
   out_5970172216795139044[58] = 0.0;
   out_5970172216795139044[59] = 0.0;
   out_5970172216795139044[60] = 1.0;
   out_5970172216795139044[61] = 0.0;
   out_5970172216795139044[62] = 0.0;
   out_5970172216795139044[63] = 0.0;
   out_5970172216795139044[64] = 0.0;
   out_5970172216795139044[65] = 0.0;
   out_5970172216795139044[66] = 0.0;
   out_5970172216795139044[67] = 0.0;
   out_5970172216795139044[68] = 0.0;
   out_5970172216795139044[69] = 0.0;
   out_5970172216795139044[70] = 1.0;
   out_5970172216795139044[71] = 0.0;
   out_5970172216795139044[72] = 0.0;
   out_5970172216795139044[73] = 0.0;
   out_5970172216795139044[74] = 0.0;
   out_5970172216795139044[75] = 0.0;
   out_5970172216795139044[76] = 0.0;
   out_5970172216795139044[77] = 0.0;
   out_5970172216795139044[78] = 0.0;
   out_5970172216795139044[79] = 0.0;
   out_5970172216795139044[80] = 1.0;
}
void f_fun(double *state, double dt, double *out_5396416553615438761) {
   out_5396416553615438761[0] = state[0];
   out_5396416553615438761[1] = state[1];
   out_5396416553615438761[2] = state[2];
   out_5396416553615438761[3] = state[3];
   out_5396416553615438761[4] = state[4];
   out_5396416553615438761[5] = dt*(stiffness_front*(-state[2] - state[3] + state[7])*state[0]/state[1] + (-stiffness_front*state[0] - stiffness_rear*state[0])*state[5]/state[4] + ((-center_to_front*stiffness_front*state[0] + center_to_rear*stiffness_rear*state[0])/state[4] - state[4])*state[6] - 9.8100000000000005*state[8]) + state[5];
   out_5396416553615438761[6] = dt*(center_to_front*stiffness_front*(-state[2] - state[3] + state[7])*state[0]/(rotational_inertia*state[1]) + (-center_to_front*stiffness_front*state[0] + center_to_rear*stiffness_rear*state[0])*state[5]/(rotational_inertia*state[4]) + (-pow(center_to_front, 2)*stiffness_front*state[0] - pow(center_to_rear, 2)*stiffness_rear*state[0])*state[6]/(rotational_inertia*state[4])) + state[6];
   out_5396416553615438761[7] = state[7];
   out_5396416553615438761[8] = state[8];
}
void F_fun(double *state, double dt, double *out_9127477085624119917) {
   out_9127477085624119917[0] = 1;
   out_9127477085624119917[1] = 0;
   out_9127477085624119917[2] = 0;
   out_9127477085624119917[3] = 0;
   out_9127477085624119917[4] = 0;
   out_9127477085624119917[5] = 0;
   out_9127477085624119917[6] = 0;
   out_9127477085624119917[7] = 0;
   out_9127477085624119917[8] = 0;
   out_9127477085624119917[9] = 0;
   out_9127477085624119917[10] = 1;
   out_9127477085624119917[11] = 0;
   out_9127477085624119917[12] = 0;
   out_9127477085624119917[13] = 0;
   out_9127477085624119917[14] = 0;
   out_9127477085624119917[15] = 0;
   out_9127477085624119917[16] = 0;
   out_9127477085624119917[17] = 0;
   out_9127477085624119917[18] = 0;
   out_9127477085624119917[19] = 0;
   out_9127477085624119917[20] = 1;
   out_9127477085624119917[21] = 0;
   out_9127477085624119917[22] = 0;
   out_9127477085624119917[23] = 0;
   out_9127477085624119917[24] = 0;
   out_9127477085624119917[25] = 0;
   out_9127477085624119917[26] = 0;
   out_9127477085624119917[27] = 0;
   out_9127477085624119917[28] = 0;
   out_9127477085624119917[29] = 0;
   out_9127477085624119917[30] = 1;
   out_9127477085624119917[31] = 0;
   out_9127477085624119917[32] = 0;
   out_9127477085624119917[33] = 0;
   out_9127477085624119917[34] = 0;
   out_9127477085624119917[35] = 0;
   out_9127477085624119917[36] = 0;
   out_9127477085624119917[37] = 0;
   out_9127477085624119917[38] = 0;
   out_9127477085624119917[39] = 0;
   out_9127477085624119917[40] = 1;
   out_9127477085624119917[41] = 0;
   out_9127477085624119917[42] = 0;
   out_9127477085624119917[43] = 0;
   out_9127477085624119917[44] = 0;
   out_9127477085624119917[45] = dt*(stiffness_front*(-state[2] - state[3] + state[7])/state[1] + (-stiffness_front - stiffness_rear)*state[5]/state[4] + (-center_to_front*stiffness_front + center_to_rear*stiffness_rear)*state[6]/state[4]);
   out_9127477085624119917[46] = -dt*stiffness_front*(-state[2] - state[3] + state[7])*state[0]/pow(state[1], 2);
   out_9127477085624119917[47] = -dt*stiffness_front*state[0]/state[1];
   out_9127477085624119917[48] = -dt*stiffness_front*state[0]/state[1];
   out_9127477085624119917[49] = dt*(-(-stiffness_front*state[0] - stiffness_rear*state[0])*state[5]/pow(state[4], 2) + (-(-center_to_front*stiffness_front*state[0] + center_to_rear*stiffness_rear*state[0])/pow(state[4], 2) - 1)*state[6]);
   out_9127477085624119917[50] = dt*(-stiffness_front*state[0] - stiffness_rear*state[0])/state[4] + 1;
   out_9127477085624119917[51] = dt*((-center_to_front*stiffness_front*state[0] + center_to_rear*stiffness_rear*state[0])/state[4] - state[4]);
   out_9127477085624119917[52] = dt*stiffness_front*state[0]/state[1];
   out_9127477085624119917[53] = -9.8100000000000005*dt;
   out_9127477085624119917[54] = dt*(center_to_front*stiffness_front*(-state[2] - state[3] + state[7])/(rotational_inertia*state[1]) + (-center_to_front*stiffness_front + center_to_rear*stiffness_rear)*state[5]/(rotational_inertia*state[4]) + (-pow(center_to_front, 2)*stiffness_front - pow(center_to_rear, 2)*stiffness_rear)*state[6]/(rotational_inertia*state[4]));
   out_9127477085624119917[55] = -center_to_front*dt*stiffness_front*(-state[2] - state[3] + state[7])*state[0]/(rotational_inertia*pow(state[1], 2));
   out_9127477085624119917[56] = -center_to_front*dt*stiffness_front*state[0]/(rotational_inertia*state[1]);
   out_9127477085624119917[57] = -center_to_front*dt*stiffness_front*state[0]/(rotational_inertia*state[1]);
   out_9127477085624119917[58] = dt*(-(-center_to_front*stiffness_front*state[0] + center_to_rear*stiffness_rear*state[0])*state[5]/(rotational_inertia*pow(state[4], 2)) - (-pow(center_to_front, 2)*stiffness_front*state[0] - pow(center_to_rear, 2)*stiffness_rear*state[0])*state[6]/(rotational_inertia*pow(state[4], 2)));
   out_9127477085624119917[59] = dt*(-center_to_front*stiffness_front*state[0] + center_to_rear*stiffness_rear*state[0])/(rotational_inertia*state[4]);
   out_9127477085624119917[60] = dt*(-pow(center_to_front, 2)*stiffness_front*state[0] - pow(center_to_rear, 2)*stiffness_rear*state[0])/(rotational_inertia*state[4]) + 1;
   out_9127477085624119917[61] = center_to_front*dt*stiffness_front*state[0]/(rotational_inertia*state[1]);
   out_9127477085624119917[62] = 0;
   out_9127477085624119917[63] = 0;
   out_9127477085624119917[64] = 0;
   out_9127477085624119917[65] = 0;
   out_9127477085624119917[66] = 0;
   out_9127477085624119917[67] = 0;
   out_9127477085624119917[68] = 0;
   out_9127477085624119917[69] = 0;
   out_9127477085624119917[70] = 1;
   out_9127477085624119917[71] = 0;
   out_9127477085624119917[72] = 0;
   out_9127477085624119917[73] = 0;
   out_9127477085624119917[74] = 0;
   out_9127477085624119917[75] = 0;
   out_9127477085624119917[76] = 0;
   out_9127477085624119917[77] = 0;
   out_9127477085624119917[78] = 0;
   out_9127477085624119917[79] = 0;
   out_9127477085624119917[80] = 1;
}
void h_25(double *state, double *unused, double *out_4819238955400301113) {
   out_4819238955400301113[0] = state[6];
}
void H_25(double *state, double *unused, double *out_4555233823940552767) {
   out_4555233823940552767[0] = 0;
   out_4555233823940552767[1] = 0;
   out_4555233823940552767[2] = 0;
   out_4555233823940552767[3] = 0;
   out_4555233823940552767[4] = 0;
   out_4555233823940552767[5] = 0;
   out_4555233823940552767[6] = 1;
   out_4555233823940552767[7] = 0;
   out_4555233823940552767[8] = 0;
}
void h_24(double *state, double *unused, double *out_2341803062549092248) {
   out_2341803062549092248[0] = state[4];
   out_2341803062549092248[1] = state[5];
}
void H_24(double *state, double *unused, double *out_6727883422946052333) {
   out_6727883422946052333[0] = 0;
   out_6727883422946052333[1] = 0;
   out_6727883422946052333[2] = 0;
   out_6727883422946052333[3] = 0;
   out_6727883422946052333[4] = 1;
   out_6727883422946052333[5] = 0;
   out_6727883422946052333[6] = 0;
   out_6727883422946052333[7] = 0;
   out_6727883422946052333[8] = 0;
   out_6727883422946052333[9] = 0;
   out_6727883422946052333[10] = 0;
   out_6727883422946052333[11] = 0;
   out_6727883422946052333[12] = 0;
   out_6727883422946052333[13] = 0;
   out_6727883422946052333[14] = 1;
   out_6727883422946052333[15] = 0;
   out_6727883422946052333[16] = 0;
   out_6727883422946052333[17] = 0;
}
void h_30(double *state, double *unused, double *out_6856669891958899567) {
   out_6856669891958899567[0] = state[4];
}
void H_30(double *state, double *unused, double *out_2036900865433304140) {
   out_2036900865433304140[0] = 0;
   out_2036900865433304140[1] = 0;
   out_2036900865433304140[2] = 0;
   out_2036900865433304140[3] = 0;
   out_2036900865433304140[4] = 1;
   out_2036900865433304140[5] = 0;
   out_2036900865433304140[6] = 0;
   out_2036900865433304140[7] = 0;
   out_2036900865433304140[8] = 0;
}
void h_26(double *state, double *unused, double *out_7800179744860562002) {
   out_7800179744860562002[0] = state[7];
}
void H_26(double *state, double *unused, double *out_8296737142814608991) {
   out_8296737142814608991[0] = 0;
   out_8296737142814608991[1] = 0;
   out_8296737142814608991[2] = 0;
   out_8296737142814608991[3] = 0;
   out_8296737142814608991[4] = 0;
   out_8296737142814608991[5] = 0;
   out_8296737142814608991[6] = 0;
   out_8296737142814608991[7] = 1;
   out_8296737142814608991[8] = 0;
}
void h_27(double *state, double *unused, double *out_421286874118672101) {
   out_421286874118672101[0] = state[3];
}
void H_27(double *state, double *unused, double *out_4211664177233729051) {
   out_4211664177233729051[0] = 0;
   out_4211664177233729051[1] = 0;
   out_4211664177233729051[2] = 0;
   out_4211664177233729051[3] = 1;
   out_4211664177233729051[4] = 0;
   out_4211664177233729051[5] = 0;
   out_4211664177233729051[6] = 0;
   out_4211664177233729051[7] = 0;
   out_4211664177233729051[8] = 0;
}
void h_29(double *state, double *unused, double *out_3819883840514566882) {
   out_3819883840514566882[0] = state[1];
}
void H_29(double *state, double *unused, double *out_1526669521118911956) {
   out_1526669521118911956[0] = 0;
   out_1526669521118911956[1] = 1;
   out_1526669521118911956[2] = 0;
   out_1526669521118911956[3] = 0;
   out_1526669521118911956[4] = 0;
   out_1526669521118911956[5] = 0;
   out_1526669521118911956[6] = 0;
   out_1526669521118911956[7] = 0;
   out_1526669521118911956[8] = 0;
}
void h_28(double *state, double *unused, double *out_4580386393542173544) {
   out_4580386393542173544[0] = state[0];
}
void H_28(double *state, double *unused, double *out_6609068538188442530) {
   out_6609068538188442530[0] = 1;
   out_6609068538188442530[1] = 0;
   out_6609068538188442530[2] = 0;
   out_6609068538188442530[3] = 0;
   out_6609068538188442530[4] = 0;
   out_6609068538188442530[5] = 0;
   out_6609068538188442530[6] = 0;
   out_6609068538188442530[7] = 0;
   out_6609068538188442530[8] = 0;
}
void h_31(double *state, double *unused, double *out_3073700539484222246) {
   out_3073700539484222246[0] = state[8];
}
void H_31(double *state, double *unused, double *out_8922945245047960467) {
   out_8922945245047960467[0] = 0;
   out_8922945245047960467[1] = 0;
   out_8922945245047960467[2] = 0;
   out_8922945245047960467[3] = 0;
   out_8922945245047960467[4] = 0;
   out_8922945245047960467[5] = 0;
   out_8922945245047960467[6] = 0;
   out_8922945245047960467[7] = 0;
   out_8922945245047960467[8] = 1;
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
void car_err_fun(double *nom_x, double *delta_x, double *out_2585319575638778837) {
  err_fun(nom_x, delta_x, out_2585319575638778837);
}
void car_inv_err_fun(double *nom_x, double *true_x, double *out_6229340428750105677) {
  inv_err_fun(nom_x, true_x, out_6229340428750105677);
}
void car_H_mod_fun(double *state, double *out_5970172216795139044) {
  H_mod_fun(state, out_5970172216795139044);
}
void car_f_fun(double *state, double dt, double *out_5396416553615438761) {
  f_fun(state,  dt, out_5396416553615438761);
}
void car_F_fun(double *state, double dt, double *out_9127477085624119917) {
  F_fun(state,  dt, out_9127477085624119917);
}
void car_h_25(double *state, double *unused, double *out_4819238955400301113) {
  h_25(state, unused, out_4819238955400301113);
}
void car_H_25(double *state, double *unused, double *out_4555233823940552767) {
  H_25(state, unused, out_4555233823940552767);
}
void car_h_24(double *state, double *unused, double *out_2341803062549092248) {
  h_24(state, unused, out_2341803062549092248);
}
void car_H_24(double *state, double *unused, double *out_6727883422946052333) {
  H_24(state, unused, out_6727883422946052333);
}
void car_h_30(double *state, double *unused, double *out_6856669891958899567) {
  h_30(state, unused, out_6856669891958899567);
}
void car_H_30(double *state, double *unused, double *out_2036900865433304140) {
  H_30(state, unused, out_2036900865433304140);
}
void car_h_26(double *state, double *unused, double *out_7800179744860562002) {
  h_26(state, unused, out_7800179744860562002);
}
void car_H_26(double *state, double *unused, double *out_8296737142814608991) {
  H_26(state, unused, out_8296737142814608991);
}
void car_h_27(double *state, double *unused, double *out_421286874118672101) {
  h_27(state, unused, out_421286874118672101);
}
void car_H_27(double *state, double *unused, double *out_4211664177233729051) {
  H_27(state, unused, out_4211664177233729051);
}
void car_h_29(double *state, double *unused, double *out_3819883840514566882) {
  h_29(state, unused, out_3819883840514566882);
}
void car_H_29(double *state, double *unused, double *out_1526669521118911956) {
  H_29(state, unused, out_1526669521118911956);
}
void car_h_28(double *state, double *unused, double *out_4580386393542173544) {
  h_28(state, unused, out_4580386393542173544);
}
void car_H_28(double *state, double *unused, double *out_6609068538188442530) {
  H_28(state, unused, out_6609068538188442530);
}
void car_h_31(double *state, double *unused, double *out_3073700539484222246) {
  h_31(state, unused, out_3073700539484222246);
}
void car_H_31(double *state, double *unused, double *out_8922945245047960467) {
  H_31(state, unused, out_8922945245047960467);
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
