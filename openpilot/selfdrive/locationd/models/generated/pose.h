#pragma once
#include "rednose/helpers/ekf.h"
extern "C" {
void pose_update_4(double *in_x, double *in_P, double *in_z, double *in_R, double *in_ea);
void pose_update_10(double *in_x, double *in_P, double *in_z, double *in_R, double *in_ea);
void pose_update_13(double *in_x, double *in_P, double *in_z, double *in_R, double *in_ea);
void pose_update_14(double *in_x, double *in_P, double *in_z, double *in_R, double *in_ea);
void pose_err_fun(double *nom_x, double *delta_x, double *out_4726641541494549759);
void pose_inv_err_fun(double *nom_x, double *true_x, double *out_7293316936982710781);
void pose_H_mod_fun(double *state, double *out_5874424866602579122);
void pose_f_fun(double *state, double dt, double *out_6968672456728196895);
void pose_F_fun(double *state, double dt, double *out_6359796760809157733);
void pose_h_4(double *state, double *unused, double *out_2763437836033886306);
void pose_H_4(double *state, double *unused, double *out_4676477384719681018);
void pose_h_10(double *state, double *unused, double *out_6086571954593183259);
void pose_H_10(double *state, double *unused, double *out_4402074691960724212);
void pose_h_13(double *state, double *unused, double *out_1875809523738481941);
void pose_H_13(double *state, double *unused, double *out_8510232848022205042);
void pose_h_14(double *state, double *unused, double *out_6629407186403003819);
void pose_H_14(double *state, double *unused, double *out_7759265817015053314);
void pose_predict(double *in_x, double *in_P, double *in_Q, double dt);
}