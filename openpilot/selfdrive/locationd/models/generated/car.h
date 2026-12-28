#pragma once
#include "rednose/helpers/ekf.h"
extern "C" {
void car_update_25(double *in_x, double *in_P, double *in_z, double *in_R, double *in_ea);
void car_update_24(double *in_x, double *in_P, double *in_z, double *in_R, double *in_ea);
void car_update_30(double *in_x, double *in_P, double *in_z, double *in_R, double *in_ea);
void car_update_26(double *in_x, double *in_P, double *in_z, double *in_R, double *in_ea);
void car_update_27(double *in_x, double *in_P, double *in_z, double *in_R, double *in_ea);
void car_update_29(double *in_x, double *in_P, double *in_z, double *in_R, double *in_ea);
void car_update_28(double *in_x, double *in_P, double *in_z, double *in_R, double *in_ea);
void car_update_31(double *in_x, double *in_P, double *in_z, double *in_R, double *in_ea);
void car_err_fun(double *nom_x, double *delta_x, double *out_2585319575638778837);
void car_inv_err_fun(double *nom_x, double *true_x, double *out_6229340428750105677);
void car_H_mod_fun(double *state, double *out_5970172216795139044);
void car_f_fun(double *state, double dt, double *out_5396416553615438761);
void car_F_fun(double *state, double dt, double *out_9127477085624119917);
void car_h_25(double *state, double *unused, double *out_4819238955400301113);
void car_H_25(double *state, double *unused, double *out_4555233823940552767);
void car_h_24(double *state, double *unused, double *out_2341803062549092248);
void car_H_24(double *state, double *unused, double *out_6727883422946052333);
void car_h_30(double *state, double *unused, double *out_6856669891958899567);
void car_H_30(double *state, double *unused, double *out_2036900865433304140);
void car_h_26(double *state, double *unused, double *out_7800179744860562002);
void car_H_26(double *state, double *unused, double *out_8296737142814608991);
void car_h_27(double *state, double *unused, double *out_421286874118672101);
void car_H_27(double *state, double *unused, double *out_4211664177233729051);
void car_h_29(double *state, double *unused, double *out_3819883840514566882);
void car_H_29(double *state, double *unused, double *out_1526669521118911956);
void car_h_28(double *state, double *unused, double *out_4580386393542173544);
void car_H_28(double *state, double *unused, double *out_6609068538188442530);
void car_h_31(double *state, double *unused, double *out_3073700539484222246);
void car_H_31(double *state, double *unused, double *out_8922945245047960467);
void car_predict(double *in_x, double *in_P, double *in_Q, double dt);
void car_set_rotational_inertia(double x);
void car_set_center_to_front(double x);
void car_set_center_to_rear(double x);
void car_set_stiffness_front(double x);
void car_set_stiffness_rear(double x);
}