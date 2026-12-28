#pragma once
#include "rednose/helpers/ekf.h"
extern "C" {
void pose_update_4(double *in_x, double *in_P, double *in_z, double *in_R, double *in_ea);
void pose_update_10(double *in_x, double *in_P, double *in_z, double *in_R, double *in_ea);
void pose_update_13(double *in_x, double *in_P, double *in_z, double *in_R, double *in_ea);
void pose_update_14(double *in_x, double *in_P, double *in_z, double *in_R, double *in_ea);
void pose_err_fun(double *nom_x, double *delta_x, double *out_997014461950394097);
void pose_inv_err_fun(double *nom_x, double *true_x, double *out_6353800123876029529);
void pose_H_mod_fun(double *state, double *out_3424902227471290975);
void pose_f_fun(double *state, double dt, double *out_6127419031156869083);
void pose_F_fun(double *state, double dt, double *out_7014670293275445505);
void pose_h_4(double *state, double *unused, double *out_6313034864693947496);
void pose_H_4(double *state, double *unused, double *out_7196709437315198547);
void pose_h_10(double *state, double *unused, double *out_7961301048127550649);
void pose_H_10(double *state, double *unused, double *out_711629252157598912);
void pose_h_13(double *state, double *unused, double *out_299714913723951974);
void pose_H_13(double *state, double *unused, double *out_8037760811062020268);
void pose_h_14(double *state, double *unused, double *out_5188196293456747057);
void pose_H_14(double *state, double *unused, double *out_4113921005019826251);
void pose_predict(double *in_x, double *in_P, double *in_Q, double dt);
}