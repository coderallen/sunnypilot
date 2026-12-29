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
void car_err_fun(double *nom_x, double *delta_x, double *out_7119436666342758383);
void car_inv_err_fun(double *nom_x, double *true_x, double *out_3249327872718622309);
void car_H_mod_fun(double *state, double *out_5691979421073740747);
void car_f_fun(double *state, double dt, double *out_3145090901158242747);
void car_F_fun(double *state, double dt, double *out_6613839638210403431);
void car_h_25(double *state, double *unused, double *out_9174772582558398498);
void car_H_25(double *state, double *unused, double *out_9215028059719105895);
void car_h_24(double *state, double *unused, double *out_8464288250507234329);
void car_H_24(double *state, double *unused, double *out_8835070709636586226);
void car_h_30(double *state, double *unused, double *out_1390698840397103933);
void car_H_30(double *state, double *unused, double *out_6696695101211857268);
void car_h_26(double *state, double *unused, double *out_3571681157284189299);
void car_H_26(double *state, double *unused, double *out_5910502089958305294);
void car_h_27(double *state, double *unused, double *out_3689688551217566043);
void car_H_27(double *state, double *unused, double *out_4473101030027914051);
void car_h_29(double *state, double *unused, double *out_8393461544190169712);
void car_H_29(double *state, double *unused, double *out_6186463756897465084);
void car_h_28(double *state, double *unused, double *out_8691361818878411688);
void car_H_28(double *state, double *unused, double *out_7177881299742555958);
void car_h_31(double *state, double *unused, double *out_6227046592202913537);
void car_H_31(double *state, double *unused, double *out_2138352809207288642);
void car_predict(double *in_x, double *in_P, double *in_Q, double dt);
void car_set_rotational_inertia(double x);
void car_set_center_to_front(double x);
void car_set_center_to_rear(double x);
void car_set_stiffness_front(double x);
void car_set_stiffness_rear(double x);
}