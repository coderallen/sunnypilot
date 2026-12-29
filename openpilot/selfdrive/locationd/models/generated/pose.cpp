#include "pose.h"

namespace {
#define DIM 18
#define EDIM 18
#define MEDIM 18
typedef void (*Hfun)(double *, double *, double *);
const static double MAHA_THRESH_4 = 7.814727903251177;
const static double MAHA_THRESH_10 = 7.814727903251177;
const static double MAHA_THRESH_13 = 7.814727903251177;
const static double MAHA_THRESH_14 = 7.814727903251177;

/******************************************************************************
 *                      Code generated with SymPy 1.14.0                      *
 *                                                                            *
 *              See http://www.sympy.org/ for more information.               *
 *                                                                            *
 *                         This file is part of 'ekf'                         *
 ******************************************************************************/
void err_fun(double *nom_x, double *delta_x, double *out_4726641541494549759) {
   out_4726641541494549759[0] = delta_x[0] + nom_x[0];
   out_4726641541494549759[1] = delta_x[1] + nom_x[1];
   out_4726641541494549759[2] = delta_x[2] + nom_x[2];
   out_4726641541494549759[3] = delta_x[3] + nom_x[3];
   out_4726641541494549759[4] = delta_x[4] + nom_x[4];
   out_4726641541494549759[5] = delta_x[5] + nom_x[5];
   out_4726641541494549759[6] = delta_x[6] + nom_x[6];
   out_4726641541494549759[7] = delta_x[7] + nom_x[7];
   out_4726641541494549759[8] = delta_x[8] + nom_x[8];
   out_4726641541494549759[9] = delta_x[9] + nom_x[9];
   out_4726641541494549759[10] = delta_x[10] + nom_x[10];
   out_4726641541494549759[11] = delta_x[11] + nom_x[11];
   out_4726641541494549759[12] = delta_x[12] + nom_x[12];
   out_4726641541494549759[13] = delta_x[13] + nom_x[13];
   out_4726641541494549759[14] = delta_x[14] + nom_x[14];
   out_4726641541494549759[15] = delta_x[15] + nom_x[15];
   out_4726641541494549759[16] = delta_x[16] + nom_x[16];
   out_4726641541494549759[17] = delta_x[17] + nom_x[17];
}
void inv_err_fun(double *nom_x, double *true_x, double *out_7293316936982710781) {
   out_7293316936982710781[0] = -nom_x[0] + true_x[0];
   out_7293316936982710781[1] = -nom_x[1] + true_x[1];
   out_7293316936982710781[2] = -nom_x[2] + true_x[2];
   out_7293316936982710781[3] = -nom_x[3] + true_x[3];
   out_7293316936982710781[4] = -nom_x[4] + true_x[4];
   out_7293316936982710781[5] = -nom_x[5] + true_x[5];
   out_7293316936982710781[6] = -nom_x[6] + true_x[6];
   out_7293316936982710781[7] = -nom_x[7] + true_x[7];
   out_7293316936982710781[8] = -nom_x[8] + true_x[8];
   out_7293316936982710781[9] = -nom_x[9] + true_x[9];
   out_7293316936982710781[10] = -nom_x[10] + true_x[10];
   out_7293316936982710781[11] = -nom_x[11] + true_x[11];
   out_7293316936982710781[12] = -nom_x[12] + true_x[12];
   out_7293316936982710781[13] = -nom_x[13] + true_x[13];
   out_7293316936982710781[14] = -nom_x[14] + true_x[14];
   out_7293316936982710781[15] = -nom_x[15] + true_x[15];
   out_7293316936982710781[16] = -nom_x[16] + true_x[16];
   out_7293316936982710781[17] = -nom_x[17] + true_x[17];
}
void H_mod_fun(double *state, double *out_5874424866602579122) {
   out_5874424866602579122[0] = 1.0;
   out_5874424866602579122[1] = 0.0;
   out_5874424866602579122[2] = 0.0;
   out_5874424866602579122[3] = 0.0;
   out_5874424866602579122[4] = 0.0;
   out_5874424866602579122[5] = 0.0;
   out_5874424866602579122[6] = 0.0;
   out_5874424866602579122[7] = 0.0;
   out_5874424866602579122[8] = 0.0;
   out_5874424866602579122[9] = 0.0;
   out_5874424866602579122[10] = 0.0;
   out_5874424866602579122[11] = 0.0;
   out_5874424866602579122[12] = 0.0;
   out_5874424866602579122[13] = 0.0;
   out_5874424866602579122[14] = 0.0;
   out_5874424866602579122[15] = 0.0;
   out_5874424866602579122[16] = 0.0;
   out_5874424866602579122[17] = 0.0;
   out_5874424866602579122[18] = 0.0;
   out_5874424866602579122[19] = 1.0;
   out_5874424866602579122[20] = 0.0;
   out_5874424866602579122[21] = 0.0;
   out_5874424866602579122[22] = 0.0;
   out_5874424866602579122[23] = 0.0;
   out_5874424866602579122[24] = 0.0;
   out_5874424866602579122[25] = 0.0;
   out_5874424866602579122[26] = 0.0;
   out_5874424866602579122[27] = 0.0;
   out_5874424866602579122[28] = 0.0;
   out_5874424866602579122[29] = 0.0;
   out_5874424866602579122[30] = 0.0;
   out_5874424866602579122[31] = 0.0;
   out_5874424866602579122[32] = 0.0;
   out_5874424866602579122[33] = 0.0;
   out_5874424866602579122[34] = 0.0;
   out_5874424866602579122[35] = 0.0;
   out_5874424866602579122[36] = 0.0;
   out_5874424866602579122[37] = 0.0;
   out_5874424866602579122[38] = 1.0;
   out_5874424866602579122[39] = 0.0;
   out_5874424866602579122[40] = 0.0;
   out_5874424866602579122[41] = 0.0;
   out_5874424866602579122[42] = 0.0;
   out_5874424866602579122[43] = 0.0;
   out_5874424866602579122[44] = 0.0;
   out_5874424866602579122[45] = 0.0;
   out_5874424866602579122[46] = 0.0;
   out_5874424866602579122[47] = 0.0;
   out_5874424866602579122[48] = 0.0;
   out_5874424866602579122[49] = 0.0;
   out_5874424866602579122[50] = 0.0;
   out_5874424866602579122[51] = 0.0;
   out_5874424866602579122[52] = 0.0;
   out_5874424866602579122[53] = 0.0;
   out_5874424866602579122[54] = 0.0;
   out_5874424866602579122[55] = 0.0;
   out_5874424866602579122[56] = 0.0;
   out_5874424866602579122[57] = 1.0;
   out_5874424866602579122[58] = 0.0;
   out_5874424866602579122[59] = 0.0;
   out_5874424866602579122[60] = 0.0;
   out_5874424866602579122[61] = 0.0;
   out_5874424866602579122[62] = 0.0;
   out_5874424866602579122[63] = 0.0;
   out_5874424866602579122[64] = 0.0;
   out_5874424866602579122[65] = 0.0;
   out_5874424866602579122[66] = 0.0;
   out_5874424866602579122[67] = 0.0;
   out_5874424866602579122[68] = 0.0;
   out_5874424866602579122[69] = 0.0;
   out_5874424866602579122[70] = 0.0;
   out_5874424866602579122[71] = 0.0;
   out_5874424866602579122[72] = 0.0;
   out_5874424866602579122[73] = 0.0;
   out_5874424866602579122[74] = 0.0;
   out_5874424866602579122[75] = 0.0;
   out_5874424866602579122[76] = 1.0;
   out_5874424866602579122[77] = 0.0;
   out_5874424866602579122[78] = 0.0;
   out_5874424866602579122[79] = 0.0;
   out_5874424866602579122[80] = 0.0;
   out_5874424866602579122[81] = 0.0;
   out_5874424866602579122[82] = 0.0;
   out_5874424866602579122[83] = 0.0;
   out_5874424866602579122[84] = 0.0;
   out_5874424866602579122[85] = 0.0;
   out_5874424866602579122[86] = 0.0;
   out_5874424866602579122[87] = 0.0;
   out_5874424866602579122[88] = 0.0;
   out_5874424866602579122[89] = 0.0;
   out_5874424866602579122[90] = 0.0;
   out_5874424866602579122[91] = 0.0;
   out_5874424866602579122[92] = 0.0;
   out_5874424866602579122[93] = 0.0;
   out_5874424866602579122[94] = 0.0;
   out_5874424866602579122[95] = 1.0;
   out_5874424866602579122[96] = 0.0;
   out_5874424866602579122[97] = 0.0;
   out_5874424866602579122[98] = 0.0;
   out_5874424866602579122[99] = 0.0;
   out_5874424866602579122[100] = 0.0;
   out_5874424866602579122[101] = 0.0;
   out_5874424866602579122[102] = 0.0;
   out_5874424866602579122[103] = 0.0;
   out_5874424866602579122[104] = 0.0;
   out_5874424866602579122[105] = 0.0;
   out_5874424866602579122[106] = 0.0;
   out_5874424866602579122[107] = 0.0;
   out_5874424866602579122[108] = 0.0;
   out_5874424866602579122[109] = 0.0;
   out_5874424866602579122[110] = 0.0;
   out_5874424866602579122[111] = 0.0;
   out_5874424866602579122[112] = 0.0;
   out_5874424866602579122[113] = 0.0;
   out_5874424866602579122[114] = 1.0;
   out_5874424866602579122[115] = 0.0;
   out_5874424866602579122[116] = 0.0;
   out_5874424866602579122[117] = 0.0;
   out_5874424866602579122[118] = 0.0;
   out_5874424866602579122[119] = 0.0;
   out_5874424866602579122[120] = 0.0;
   out_5874424866602579122[121] = 0.0;
   out_5874424866602579122[122] = 0.0;
   out_5874424866602579122[123] = 0.0;
   out_5874424866602579122[124] = 0.0;
   out_5874424866602579122[125] = 0.0;
   out_5874424866602579122[126] = 0.0;
   out_5874424866602579122[127] = 0.0;
   out_5874424866602579122[128] = 0.0;
   out_5874424866602579122[129] = 0.0;
   out_5874424866602579122[130] = 0.0;
   out_5874424866602579122[131] = 0.0;
   out_5874424866602579122[132] = 0.0;
   out_5874424866602579122[133] = 1.0;
   out_5874424866602579122[134] = 0.0;
   out_5874424866602579122[135] = 0.0;
   out_5874424866602579122[136] = 0.0;
   out_5874424866602579122[137] = 0.0;
   out_5874424866602579122[138] = 0.0;
   out_5874424866602579122[139] = 0.0;
   out_5874424866602579122[140] = 0.0;
   out_5874424866602579122[141] = 0.0;
   out_5874424866602579122[142] = 0.0;
   out_5874424866602579122[143] = 0.0;
   out_5874424866602579122[144] = 0.0;
   out_5874424866602579122[145] = 0.0;
   out_5874424866602579122[146] = 0.0;
   out_5874424866602579122[147] = 0.0;
   out_5874424866602579122[148] = 0.0;
   out_5874424866602579122[149] = 0.0;
   out_5874424866602579122[150] = 0.0;
   out_5874424866602579122[151] = 0.0;
   out_5874424866602579122[152] = 1.0;
   out_5874424866602579122[153] = 0.0;
   out_5874424866602579122[154] = 0.0;
   out_5874424866602579122[155] = 0.0;
   out_5874424866602579122[156] = 0.0;
   out_5874424866602579122[157] = 0.0;
   out_5874424866602579122[158] = 0.0;
   out_5874424866602579122[159] = 0.0;
   out_5874424866602579122[160] = 0.0;
   out_5874424866602579122[161] = 0.0;
   out_5874424866602579122[162] = 0.0;
   out_5874424866602579122[163] = 0.0;
   out_5874424866602579122[164] = 0.0;
   out_5874424866602579122[165] = 0.0;
   out_5874424866602579122[166] = 0.0;
   out_5874424866602579122[167] = 0.0;
   out_5874424866602579122[168] = 0.0;
   out_5874424866602579122[169] = 0.0;
   out_5874424866602579122[170] = 0.0;
   out_5874424866602579122[171] = 1.0;
   out_5874424866602579122[172] = 0.0;
   out_5874424866602579122[173] = 0.0;
   out_5874424866602579122[174] = 0.0;
   out_5874424866602579122[175] = 0.0;
   out_5874424866602579122[176] = 0.0;
   out_5874424866602579122[177] = 0.0;
   out_5874424866602579122[178] = 0.0;
   out_5874424866602579122[179] = 0.0;
   out_5874424866602579122[180] = 0.0;
   out_5874424866602579122[181] = 0.0;
   out_5874424866602579122[182] = 0.0;
   out_5874424866602579122[183] = 0.0;
   out_5874424866602579122[184] = 0.0;
   out_5874424866602579122[185] = 0.0;
   out_5874424866602579122[186] = 0.0;
   out_5874424866602579122[187] = 0.0;
   out_5874424866602579122[188] = 0.0;
   out_5874424866602579122[189] = 0.0;
   out_5874424866602579122[190] = 1.0;
   out_5874424866602579122[191] = 0.0;
   out_5874424866602579122[192] = 0.0;
   out_5874424866602579122[193] = 0.0;
   out_5874424866602579122[194] = 0.0;
   out_5874424866602579122[195] = 0.0;
   out_5874424866602579122[196] = 0.0;
   out_5874424866602579122[197] = 0.0;
   out_5874424866602579122[198] = 0.0;
   out_5874424866602579122[199] = 0.0;
   out_5874424866602579122[200] = 0.0;
   out_5874424866602579122[201] = 0.0;
   out_5874424866602579122[202] = 0.0;
   out_5874424866602579122[203] = 0.0;
   out_5874424866602579122[204] = 0.0;
   out_5874424866602579122[205] = 0.0;
   out_5874424866602579122[206] = 0.0;
   out_5874424866602579122[207] = 0.0;
   out_5874424866602579122[208] = 0.0;
   out_5874424866602579122[209] = 1.0;
   out_5874424866602579122[210] = 0.0;
   out_5874424866602579122[211] = 0.0;
   out_5874424866602579122[212] = 0.0;
   out_5874424866602579122[213] = 0.0;
   out_5874424866602579122[214] = 0.0;
   out_5874424866602579122[215] = 0.0;
   out_5874424866602579122[216] = 0.0;
   out_5874424866602579122[217] = 0.0;
   out_5874424866602579122[218] = 0.0;
   out_5874424866602579122[219] = 0.0;
   out_5874424866602579122[220] = 0.0;
   out_5874424866602579122[221] = 0.0;
   out_5874424866602579122[222] = 0.0;
   out_5874424866602579122[223] = 0.0;
   out_5874424866602579122[224] = 0.0;
   out_5874424866602579122[225] = 0.0;
   out_5874424866602579122[226] = 0.0;
   out_5874424866602579122[227] = 0.0;
   out_5874424866602579122[228] = 1.0;
   out_5874424866602579122[229] = 0.0;
   out_5874424866602579122[230] = 0.0;
   out_5874424866602579122[231] = 0.0;
   out_5874424866602579122[232] = 0.0;
   out_5874424866602579122[233] = 0.0;
   out_5874424866602579122[234] = 0.0;
   out_5874424866602579122[235] = 0.0;
   out_5874424866602579122[236] = 0.0;
   out_5874424866602579122[237] = 0.0;
   out_5874424866602579122[238] = 0.0;
   out_5874424866602579122[239] = 0.0;
   out_5874424866602579122[240] = 0.0;
   out_5874424866602579122[241] = 0.0;
   out_5874424866602579122[242] = 0.0;
   out_5874424866602579122[243] = 0.0;
   out_5874424866602579122[244] = 0.0;
   out_5874424866602579122[245] = 0.0;
   out_5874424866602579122[246] = 0.0;
   out_5874424866602579122[247] = 1.0;
   out_5874424866602579122[248] = 0.0;
   out_5874424866602579122[249] = 0.0;
   out_5874424866602579122[250] = 0.0;
   out_5874424866602579122[251] = 0.0;
   out_5874424866602579122[252] = 0.0;
   out_5874424866602579122[253] = 0.0;
   out_5874424866602579122[254] = 0.0;
   out_5874424866602579122[255] = 0.0;
   out_5874424866602579122[256] = 0.0;
   out_5874424866602579122[257] = 0.0;
   out_5874424866602579122[258] = 0.0;
   out_5874424866602579122[259] = 0.0;
   out_5874424866602579122[260] = 0.0;
   out_5874424866602579122[261] = 0.0;
   out_5874424866602579122[262] = 0.0;
   out_5874424866602579122[263] = 0.0;
   out_5874424866602579122[264] = 0.0;
   out_5874424866602579122[265] = 0.0;
   out_5874424866602579122[266] = 1.0;
   out_5874424866602579122[267] = 0.0;
   out_5874424866602579122[268] = 0.0;
   out_5874424866602579122[269] = 0.0;
   out_5874424866602579122[270] = 0.0;
   out_5874424866602579122[271] = 0.0;
   out_5874424866602579122[272] = 0.0;
   out_5874424866602579122[273] = 0.0;
   out_5874424866602579122[274] = 0.0;
   out_5874424866602579122[275] = 0.0;
   out_5874424866602579122[276] = 0.0;
   out_5874424866602579122[277] = 0.0;
   out_5874424866602579122[278] = 0.0;
   out_5874424866602579122[279] = 0.0;
   out_5874424866602579122[280] = 0.0;
   out_5874424866602579122[281] = 0.0;
   out_5874424866602579122[282] = 0.0;
   out_5874424866602579122[283] = 0.0;
   out_5874424866602579122[284] = 0.0;
   out_5874424866602579122[285] = 1.0;
   out_5874424866602579122[286] = 0.0;
   out_5874424866602579122[287] = 0.0;
   out_5874424866602579122[288] = 0.0;
   out_5874424866602579122[289] = 0.0;
   out_5874424866602579122[290] = 0.0;
   out_5874424866602579122[291] = 0.0;
   out_5874424866602579122[292] = 0.0;
   out_5874424866602579122[293] = 0.0;
   out_5874424866602579122[294] = 0.0;
   out_5874424866602579122[295] = 0.0;
   out_5874424866602579122[296] = 0.0;
   out_5874424866602579122[297] = 0.0;
   out_5874424866602579122[298] = 0.0;
   out_5874424866602579122[299] = 0.0;
   out_5874424866602579122[300] = 0.0;
   out_5874424866602579122[301] = 0.0;
   out_5874424866602579122[302] = 0.0;
   out_5874424866602579122[303] = 0.0;
   out_5874424866602579122[304] = 1.0;
   out_5874424866602579122[305] = 0.0;
   out_5874424866602579122[306] = 0.0;
   out_5874424866602579122[307] = 0.0;
   out_5874424866602579122[308] = 0.0;
   out_5874424866602579122[309] = 0.0;
   out_5874424866602579122[310] = 0.0;
   out_5874424866602579122[311] = 0.0;
   out_5874424866602579122[312] = 0.0;
   out_5874424866602579122[313] = 0.0;
   out_5874424866602579122[314] = 0.0;
   out_5874424866602579122[315] = 0.0;
   out_5874424866602579122[316] = 0.0;
   out_5874424866602579122[317] = 0.0;
   out_5874424866602579122[318] = 0.0;
   out_5874424866602579122[319] = 0.0;
   out_5874424866602579122[320] = 0.0;
   out_5874424866602579122[321] = 0.0;
   out_5874424866602579122[322] = 0.0;
   out_5874424866602579122[323] = 1.0;
}
void f_fun(double *state, double dt, double *out_6968672456728196895) {
   out_6968672456728196895[0] = atan2((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) - (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) + sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), -(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]));
   out_6968672456728196895[1] = asin(sin(dt*state[7])*cos(state[0])*cos(state[1]) - sin(dt*state[8])*sin(state[0])*cos(dt*state[7])*cos(state[1]) + sin(state[1])*cos(dt*state[7])*cos(dt*state[8]));
   out_6968672456728196895[2] = atan2(-(-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]), -(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]));
   out_6968672456728196895[3] = dt*state[12] + state[3];
   out_6968672456728196895[4] = dt*state[13] + state[4];
   out_6968672456728196895[5] = dt*state[14] + state[5];
   out_6968672456728196895[6] = state[6];
   out_6968672456728196895[7] = state[7];
   out_6968672456728196895[8] = state[8];
   out_6968672456728196895[9] = state[9];
   out_6968672456728196895[10] = state[10];
   out_6968672456728196895[11] = state[11];
   out_6968672456728196895[12] = state[12];
   out_6968672456728196895[13] = state[13];
   out_6968672456728196895[14] = state[14];
   out_6968672456728196895[15] = state[15];
   out_6968672456728196895[16] = state[16];
   out_6968672456728196895[17] = state[17];
}
void F_fun(double *state, double dt, double *out_6359796760809157733) {
   out_6359796760809157733[0] = ((-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*cos(state[0])*cos(state[1]) - sin(state[0])*cos(dt*state[6])*cos(dt*state[7])*cos(state[1]))*(-(sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) + (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) - sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]))/(pow(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2) + pow((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) - (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) + sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2)) + ((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*cos(state[0])*cos(state[1]) - sin(dt*state[6])*sin(state[0])*cos(dt*state[7])*cos(state[1]))*(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]))/(pow(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2) + pow((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) - (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) + sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2));
   out_6359796760809157733[1] = ((-sin(dt*state[6])*sin(dt*state[8]) - sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*cos(state[1]) - (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*sin(state[1]) - sin(state[1])*cos(dt*state[6])*cos(dt*state[7])*cos(state[0]))*(-(sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) + (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) - sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]))/(pow(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2) + pow((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) - (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) + sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2)) + (-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]))*(-(sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*sin(state[1]) + (-sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) + sin(dt*state[8])*cos(dt*state[6]))*cos(state[1]) - sin(dt*state[6])*sin(state[1])*cos(dt*state[7])*cos(state[0]))/(pow(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2) + pow((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) - (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) + sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2));
   out_6359796760809157733[2] = 0;
   out_6359796760809157733[3] = 0;
   out_6359796760809157733[4] = 0;
   out_6359796760809157733[5] = 0;
   out_6359796760809157733[6] = (-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]))*(dt*cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]) + (-dt*sin(dt*state[6])*sin(dt*state[8]) - dt*sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-dt*sin(dt*state[6])*cos(dt*state[8]) + dt*sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]))/(pow(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2) + pow((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) - (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) + sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2)) + (-(sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) + (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) - sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]))*(-dt*sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]) + (-dt*sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) - dt*cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) + (dt*sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - dt*sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]))/(pow(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2) + pow((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) - (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) + sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2));
   out_6359796760809157733[7] = (-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]))*(-dt*sin(dt*state[6])*sin(dt*state[7])*cos(state[0])*cos(state[1]) + dt*sin(dt*state[6])*sin(dt*state[8])*sin(state[0])*cos(dt*state[7])*cos(state[1]) - dt*sin(dt*state[6])*sin(state[1])*cos(dt*state[7])*cos(dt*state[8]))/(pow(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2) + pow((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) - (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) + sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2)) + (-(sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) + (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) - sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]))*(-dt*sin(dt*state[7])*cos(dt*state[6])*cos(state[0])*cos(state[1]) + dt*sin(dt*state[8])*sin(state[0])*cos(dt*state[6])*cos(dt*state[7])*cos(state[1]) - dt*sin(state[1])*cos(dt*state[6])*cos(dt*state[7])*cos(dt*state[8]))/(pow(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2) + pow((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) - (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) + sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2));
   out_6359796760809157733[8] = ((dt*sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + dt*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (dt*sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - dt*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]))*(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]))/(pow(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2) + pow((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) - (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) + sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2)) + ((dt*sin(dt*state[6])*sin(dt*state[8]) + dt*sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) + (-dt*sin(dt*state[6])*cos(dt*state[8]) + dt*sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]))*(-(sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) + (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) - sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]))/(pow(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2) + pow((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) - (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) + sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2));
   out_6359796760809157733[9] = 0;
   out_6359796760809157733[10] = 0;
   out_6359796760809157733[11] = 0;
   out_6359796760809157733[12] = 0;
   out_6359796760809157733[13] = 0;
   out_6359796760809157733[14] = 0;
   out_6359796760809157733[15] = 0;
   out_6359796760809157733[16] = 0;
   out_6359796760809157733[17] = 0;
   out_6359796760809157733[18] = (-sin(dt*state[7])*sin(state[0])*cos(state[1]) - sin(dt*state[8])*cos(dt*state[7])*cos(state[0])*cos(state[1]))/sqrt(1 - pow(sin(dt*state[7])*cos(state[0])*cos(state[1]) - sin(dt*state[8])*sin(state[0])*cos(dt*state[7])*cos(state[1]) + sin(state[1])*cos(dt*state[7])*cos(dt*state[8]), 2));
   out_6359796760809157733[19] = (-sin(dt*state[7])*sin(state[1])*cos(state[0]) + sin(dt*state[8])*sin(state[0])*sin(state[1])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1]))/sqrt(1 - pow(sin(dt*state[7])*cos(state[0])*cos(state[1]) - sin(dt*state[8])*sin(state[0])*cos(dt*state[7])*cos(state[1]) + sin(state[1])*cos(dt*state[7])*cos(dt*state[8]), 2));
   out_6359796760809157733[20] = 0;
   out_6359796760809157733[21] = 0;
   out_6359796760809157733[22] = 0;
   out_6359796760809157733[23] = 0;
   out_6359796760809157733[24] = 0;
   out_6359796760809157733[25] = (dt*sin(dt*state[7])*sin(dt*state[8])*sin(state[0])*cos(state[1]) - dt*sin(dt*state[7])*sin(state[1])*cos(dt*state[8]) + dt*cos(dt*state[7])*cos(state[0])*cos(state[1]))/sqrt(1 - pow(sin(dt*state[7])*cos(state[0])*cos(state[1]) - sin(dt*state[8])*sin(state[0])*cos(dt*state[7])*cos(state[1]) + sin(state[1])*cos(dt*state[7])*cos(dt*state[8]), 2));
   out_6359796760809157733[26] = (-dt*sin(dt*state[8])*sin(state[1])*cos(dt*state[7]) - dt*sin(state[0])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]))/sqrt(1 - pow(sin(dt*state[7])*cos(state[0])*cos(state[1]) - sin(dt*state[8])*sin(state[0])*cos(dt*state[7])*cos(state[1]) + sin(state[1])*cos(dt*state[7])*cos(dt*state[8]), 2));
   out_6359796760809157733[27] = 0;
   out_6359796760809157733[28] = 0;
   out_6359796760809157733[29] = 0;
   out_6359796760809157733[30] = 0;
   out_6359796760809157733[31] = 0;
   out_6359796760809157733[32] = 0;
   out_6359796760809157733[33] = 0;
   out_6359796760809157733[34] = 0;
   out_6359796760809157733[35] = 0;
   out_6359796760809157733[36] = ((sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[7]))*((-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) - (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) - sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]))/(pow(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]), 2) + pow(-(-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]), 2)) + ((-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[7]))*(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]))/(pow(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]), 2) + pow(-(-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]), 2));
   out_6359796760809157733[37] = (-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]))*(-sin(dt*state[7])*sin(state[2])*cos(state[0])*cos(state[1]) + sin(dt*state[8])*sin(state[0])*sin(state[2])*cos(dt*state[7])*cos(state[1]) - sin(state[1])*sin(state[2])*cos(dt*state[7])*cos(dt*state[8]))/(pow(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]), 2) + pow(-(-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]), 2)) + ((-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) - (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) - sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]))*(-sin(dt*state[7])*cos(state[0])*cos(state[1])*cos(state[2]) + sin(dt*state[8])*sin(state[0])*cos(dt*state[7])*cos(state[1])*cos(state[2]) - sin(state[1])*cos(dt*state[7])*cos(dt*state[8])*cos(state[2]))/(pow(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]), 2) + pow(-(-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]), 2));
   out_6359796760809157733[38] = ((-sin(state[0])*sin(state[2]) - sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]))*(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]))/(pow(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]), 2) + pow(-(-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]), 2)) + ((-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (-sin(state[0])*sin(state[1])*sin(state[2]) - cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) - sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]))*((-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) - (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) - sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]))/(pow(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]), 2) + pow(-(-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]), 2));
   out_6359796760809157733[39] = 0;
   out_6359796760809157733[40] = 0;
   out_6359796760809157733[41] = 0;
   out_6359796760809157733[42] = 0;
   out_6359796760809157733[43] = (-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]))*(dt*(sin(state[0])*cos(state[2]) - sin(state[1])*sin(state[2])*cos(state[0]))*cos(dt*state[7]) - dt*(sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[7])*sin(dt*state[8]) - dt*sin(dt*state[7])*sin(state[2])*cos(dt*state[8])*cos(state[1]))/(pow(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]), 2) + pow(-(-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]), 2)) + ((-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) - (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) - sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]))*(dt*(-sin(state[0])*sin(state[2]) - sin(state[1])*cos(state[0])*cos(state[2]))*cos(dt*state[7]) - dt*(sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[7])*sin(dt*state[8]) - dt*sin(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]))/(pow(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]), 2) + pow(-(-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]), 2));
   out_6359796760809157733[44] = (dt*(sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*cos(dt*state[7])*cos(dt*state[8]) - dt*sin(dt*state[8])*sin(state[2])*cos(dt*state[7])*cos(state[1]))*(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]))/(pow(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]), 2) + pow(-(-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]), 2)) + (dt*(sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*cos(dt*state[7])*cos(dt*state[8]) - dt*sin(dt*state[8])*cos(dt*state[7])*cos(state[1])*cos(state[2]))*((-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) - (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) - sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]))/(pow(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]), 2) + pow(-(-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]), 2));
   out_6359796760809157733[45] = 0;
   out_6359796760809157733[46] = 0;
   out_6359796760809157733[47] = 0;
   out_6359796760809157733[48] = 0;
   out_6359796760809157733[49] = 0;
   out_6359796760809157733[50] = 0;
   out_6359796760809157733[51] = 0;
   out_6359796760809157733[52] = 0;
   out_6359796760809157733[53] = 0;
   out_6359796760809157733[54] = 0;
   out_6359796760809157733[55] = 0;
   out_6359796760809157733[56] = 0;
   out_6359796760809157733[57] = 1;
   out_6359796760809157733[58] = 0;
   out_6359796760809157733[59] = 0;
   out_6359796760809157733[60] = 0;
   out_6359796760809157733[61] = 0;
   out_6359796760809157733[62] = 0;
   out_6359796760809157733[63] = 0;
   out_6359796760809157733[64] = 0;
   out_6359796760809157733[65] = 0;
   out_6359796760809157733[66] = dt;
   out_6359796760809157733[67] = 0;
   out_6359796760809157733[68] = 0;
   out_6359796760809157733[69] = 0;
   out_6359796760809157733[70] = 0;
   out_6359796760809157733[71] = 0;
   out_6359796760809157733[72] = 0;
   out_6359796760809157733[73] = 0;
   out_6359796760809157733[74] = 0;
   out_6359796760809157733[75] = 0;
   out_6359796760809157733[76] = 1;
   out_6359796760809157733[77] = 0;
   out_6359796760809157733[78] = 0;
   out_6359796760809157733[79] = 0;
   out_6359796760809157733[80] = 0;
   out_6359796760809157733[81] = 0;
   out_6359796760809157733[82] = 0;
   out_6359796760809157733[83] = 0;
   out_6359796760809157733[84] = 0;
   out_6359796760809157733[85] = dt;
   out_6359796760809157733[86] = 0;
   out_6359796760809157733[87] = 0;
   out_6359796760809157733[88] = 0;
   out_6359796760809157733[89] = 0;
   out_6359796760809157733[90] = 0;
   out_6359796760809157733[91] = 0;
   out_6359796760809157733[92] = 0;
   out_6359796760809157733[93] = 0;
   out_6359796760809157733[94] = 0;
   out_6359796760809157733[95] = 1;
   out_6359796760809157733[96] = 0;
   out_6359796760809157733[97] = 0;
   out_6359796760809157733[98] = 0;
   out_6359796760809157733[99] = 0;
   out_6359796760809157733[100] = 0;
   out_6359796760809157733[101] = 0;
   out_6359796760809157733[102] = 0;
   out_6359796760809157733[103] = 0;
   out_6359796760809157733[104] = dt;
   out_6359796760809157733[105] = 0;
   out_6359796760809157733[106] = 0;
   out_6359796760809157733[107] = 0;
   out_6359796760809157733[108] = 0;
   out_6359796760809157733[109] = 0;
   out_6359796760809157733[110] = 0;
   out_6359796760809157733[111] = 0;
   out_6359796760809157733[112] = 0;
   out_6359796760809157733[113] = 0;
   out_6359796760809157733[114] = 1;
   out_6359796760809157733[115] = 0;
   out_6359796760809157733[116] = 0;
   out_6359796760809157733[117] = 0;
   out_6359796760809157733[118] = 0;
   out_6359796760809157733[119] = 0;
   out_6359796760809157733[120] = 0;
   out_6359796760809157733[121] = 0;
   out_6359796760809157733[122] = 0;
   out_6359796760809157733[123] = 0;
   out_6359796760809157733[124] = 0;
   out_6359796760809157733[125] = 0;
   out_6359796760809157733[126] = 0;
   out_6359796760809157733[127] = 0;
   out_6359796760809157733[128] = 0;
   out_6359796760809157733[129] = 0;
   out_6359796760809157733[130] = 0;
   out_6359796760809157733[131] = 0;
   out_6359796760809157733[132] = 0;
   out_6359796760809157733[133] = 1;
   out_6359796760809157733[134] = 0;
   out_6359796760809157733[135] = 0;
   out_6359796760809157733[136] = 0;
   out_6359796760809157733[137] = 0;
   out_6359796760809157733[138] = 0;
   out_6359796760809157733[139] = 0;
   out_6359796760809157733[140] = 0;
   out_6359796760809157733[141] = 0;
   out_6359796760809157733[142] = 0;
   out_6359796760809157733[143] = 0;
   out_6359796760809157733[144] = 0;
   out_6359796760809157733[145] = 0;
   out_6359796760809157733[146] = 0;
   out_6359796760809157733[147] = 0;
   out_6359796760809157733[148] = 0;
   out_6359796760809157733[149] = 0;
   out_6359796760809157733[150] = 0;
   out_6359796760809157733[151] = 0;
   out_6359796760809157733[152] = 1;
   out_6359796760809157733[153] = 0;
   out_6359796760809157733[154] = 0;
   out_6359796760809157733[155] = 0;
   out_6359796760809157733[156] = 0;
   out_6359796760809157733[157] = 0;
   out_6359796760809157733[158] = 0;
   out_6359796760809157733[159] = 0;
   out_6359796760809157733[160] = 0;
   out_6359796760809157733[161] = 0;
   out_6359796760809157733[162] = 0;
   out_6359796760809157733[163] = 0;
   out_6359796760809157733[164] = 0;
   out_6359796760809157733[165] = 0;
   out_6359796760809157733[166] = 0;
   out_6359796760809157733[167] = 0;
   out_6359796760809157733[168] = 0;
   out_6359796760809157733[169] = 0;
   out_6359796760809157733[170] = 0;
   out_6359796760809157733[171] = 1;
   out_6359796760809157733[172] = 0;
   out_6359796760809157733[173] = 0;
   out_6359796760809157733[174] = 0;
   out_6359796760809157733[175] = 0;
   out_6359796760809157733[176] = 0;
   out_6359796760809157733[177] = 0;
   out_6359796760809157733[178] = 0;
   out_6359796760809157733[179] = 0;
   out_6359796760809157733[180] = 0;
   out_6359796760809157733[181] = 0;
   out_6359796760809157733[182] = 0;
   out_6359796760809157733[183] = 0;
   out_6359796760809157733[184] = 0;
   out_6359796760809157733[185] = 0;
   out_6359796760809157733[186] = 0;
   out_6359796760809157733[187] = 0;
   out_6359796760809157733[188] = 0;
   out_6359796760809157733[189] = 0;
   out_6359796760809157733[190] = 1;
   out_6359796760809157733[191] = 0;
   out_6359796760809157733[192] = 0;
   out_6359796760809157733[193] = 0;
   out_6359796760809157733[194] = 0;
   out_6359796760809157733[195] = 0;
   out_6359796760809157733[196] = 0;
   out_6359796760809157733[197] = 0;
   out_6359796760809157733[198] = 0;
   out_6359796760809157733[199] = 0;
   out_6359796760809157733[200] = 0;
   out_6359796760809157733[201] = 0;
   out_6359796760809157733[202] = 0;
   out_6359796760809157733[203] = 0;
   out_6359796760809157733[204] = 0;
   out_6359796760809157733[205] = 0;
   out_6359796760809157733[206] = 0;
   out_6359796760809157733[207] = 0;
   out_6359796760809157733[208] = 0;
   out_6359796760809157733[209] = 1;
   out_6359796760809157733[210] = 0;
   out_6359796760809157733[211] = 0;
   out_6359796760809157733[212] = 0;
   out_6359796760809157733[213] = 0;
   out_6359796760809157733[214] = 0;
   out_6359796760809157733[215] = 0;
   out_6359796760809157733[216] = 0;
   out_6359796760809157733[217] = 0;
   out_6359796760809157733[218] = 0;
   out_6359796760809157733[219] = 0;
   out_6359796760809157733[220] = 0;
   out_6359796760809157733[221] = 0;
   out_6359796760809157733[222] = 0;
   out_6359796760809157733[223] = 0;
   out_6359796760809157733[224] = 0;
   out_6359796760809157733[225] = 0;
   out_6359796760809157733[226] = 0;
   out_6359796760809157733[227] = 0;
   out_6359796760809157733[228] = 1;
   out_6359796760809157733[229] = 0;
   out_6359796760809157733[230] = 0;
   out_6359796760809157733[231] = 0;
   out_6359796760809157733[232] = 0;
   out_6359796760809157733[233] = 0;
   out_6359796760809157733[234] = 0;
   out_6359796760809157733[235] = 0;
   out_6359796760809157733[236] = 0;
   out_6359796760809157733[237] = 0;
   out_6359796760809157733[238] = 0;
   out_6359796760809157733[239] = 0;
   out_6359796760809157733[240] = 0;
   out_6359796760809157733[241] = 0;
   out_6359796760809157733[242] = 0;
   out_6359796760809157733[243] = 0;
   out_6359796760809157733[244] = 0;
   out_6359796760809157733[245] = 0;
   out_6359796760809157733[246] = 0;
   out_6359796760809157733[247] = 1;
   out_6359796760809157733[248] = 0;
   out_6359796760809157733[249] = 0;
   out_6359796760809157733[250] = 0;
   out_6359796760809157733[251] = 0;
   out_6359796760809157733[252] = 0;
   out_6359796760809157733[253] = 0;
   out_6359796760809157733[254] = 0;
   out_6359796760809157733[255] = 0;
   out_6359796760809157733[256] = 0;
   out_6359796760809157733[257] = 0;
   out_6359796760809157733[258] = 0;
   out_6359796760809157733[259] = 0;
   out_6359796760809157733[260] = 0;
   out_6359796760809157733[261] = 0;
   out_6359796760809157733[262] = 0;
   out_6359796760809157733[263] = 0;
   out_6359796760809157733[264] = 0;
   out_6359796760809157733[265] = 0;
   out_6359796760809157733[266] = 1;
   out_6359796760809157733[267] = 0;
   out_6359796760809157733[268] = 0;
   out_6359796760809157733[269] = 0;
   out_6359796760809157733[270] = 0;
   out_6359796760809157733[271] = 0;
   out_6359796760809157733[272] = 0;
   out_6359796760809157733[273] = 0;
   out_6359796760809157733[274] = 0;
   out_6359796760809157733[275] = 0;
   out_6359796760809157733[276] = 0;
   out_6359796760809157733[277] = 0;
   out_6359796760809157733[278] = 0;
   out_6359796760809157733[279] = 0;
   out_6359796760809157733[280] = 0;
   out_6359796760809157733[281] = 0;
   out_6359796760809157733[282] = 0;
   out_6359796760809157733[283] = 0;
   out_6359796760809157733[284] = 0;
   out_6359796760809157733[285] = 1;
   out_6359796760809157733[286] = 0;
   out_6359796760809157733[287] = 0;
   out_6359796760809157733[288] = 0;
   out_6359796760809157733[289] = 0;
   out_6359796760809157733[290] = 0;
   out_6359796760809157733[291] = 0;
   out_6359796760809157733[292] = 0;
   out_6359796760809157733[293] = 0;
   out_6359796760809157733[294] = 0;
   out_6359796760809157733[295] = 0;
   out_6359796760809157733[296] = 0;
   out_6359796760809157733[297] = 0;
   out_6359796760809157733[298] = 0;
   out_6359796760809157733[299] = 0;
   out_6359796760809157733[300] = 0;
   out_6359796760809157733[301] = 0;
   out_6359796760809157733[302] = 0;
   out_6359796760809157733[303] = 0;
   out_6359796760809157733[304] = 1;
   out_6359796760809157733[305] = 0;
   out_6359796760809157733[306] = 0;
   out_6359796760809157733[307] = 0;
   out_6359796760809157733[308] = 0;
   out_6359796760809157733[309] = 0;
   out_6359796760809157733[310] = 0;
   out_6359796760809157733[311] = 0;
   out_6359796760809157733[312] = 0;
   out_6359796760809157733[313] = 0;
   out_6359796760809157733[314] = 0;
   out_6359796760809157733[315] = 0;
   out_6359796760809157733[316] = 0;
   out_6359796760809157733[317] = 0;
   out_6359796760809157733[318] = 0;
   out_6359796760809157733[319] = 0;
   out_6359796760809157733[320] = 0;
   out_6359796760809157733[321] = 0;
   out_6359796760809157733[322] = 0;
   out_6359796760809157733[323] = 1;
}
void h_4(double *state, double *unused, double *out_2763437836033886306) {
   out_2763437836033886306[0] = state[6] + state[9];
   out_2763437836033886306[1] = state[7] + state[10];
   out_2763437836033886306[2] = state[8] + state[11];
}
void H_4(double *state, double *unused, double *out_4676477384719681018) {
   out_4676477384719681018[0] = 0;
   out_4676477384719681018[1] = 0;
   out_4676477384719681018[2] = 0;
   out_4676477384719681018[3] = 0;
   out_4676477384719681018[4] = 0;
   out_4676477384719681018[5] = 0;
   out_4676477384719681018[6] = 1;
   out_4676477384719681018[7] = 0;
   out_4676477384719681018[8] = 0;
   out_4676477384719681018[9] = 1;
   out_4676477384719681018[10] = 0;
   out_4676477384719681018[11] = 0;
   out_4676477384719681018[12] = 0;
   out_4676477384719681018[13] = 0;
   out_4676477384719681018[14] = 0;
   out_4676477384719681018[15] = 0;
   out_4676477384719681018[16] = 0;
   out_4676477384719681018[17] = 0;
   out_4676477384719681018[18] = 0;
   out_4676477384719681018[19] = 0;
   out_4676477384719681018[20] = 0;
   out_4676477384719681018[21] = 0;
   out_4676477384719681018[22] = 0;
   out_4676477384719681018[23] = 0;
   out_4676477384719681018[24] = 0;
   out_4676477384719681018[25] = 1;
   out_4676477384719681018[26] = 0;
   out_4676477384719681018[27] = 0;
   out_4676477384719681018[28] = 1;
   out_4676477384719681018[29] = 0;
   out_4676477384719681018[30] = 0;
   out_4676477384719681018[31] = 0;
   out_4676477384719681018[32] = 0;
   out_4676477384719681018[33] = 0;
   out_4676477384719681018[34] = 0;
   out_4676477384719681018[35] = 0;
   out_4676477384719681018[36] = 0;
   out_4676477384719681018[37] = 0;
   out_4676477384719681018[38] = 0;
   out_4676477384719681018[39] = 0;
   out_4676477384719681018[40] = 0;
   out_4676477384719681018[41] = 0;
   out_4676477384719681018[42] = 0;
   out_4676477384719681018[43] = 0;
   out_4676477384719681018[44] = 1;
   out_4676477384719681018[45] = 0;
   out_4676477384719681018[46] = 0;
   out_4676477384719681018[47] = 1;
   out_4676477384719681018[48] = 0;
   out_4676477384719681018[49] = 0;
   out_4676477384719681018[50] = 0;
   out_4676477384719681018[51] = 0;
   out_4676477384719681018[52] = 0;
   out_4676477384719681018[53] = 0;
}
void h_10(double *state, double *unused, double *out_6086571954593183259) {
   out_6086571954593183259[0] = 9.8100000000000005*sin(state[1]) - state[4]*state[8] + state[5]*state[7] + state[12] + state[15];
   out_6086571954593183259[1] = -9.8100000000000005*sin(state[0])*cos(state[1]) + state[3]*state[8] - state[5]*state[6] + state[13] + state[16];
   out_6086571954593183259[2] = -9.8100000000000005*cos(state[0])*cos(state[1]) - state[3]*state[7] + state[4]*state[6] + state[14] + state[17];
}
void H_10(double *state, double *unused, double *out_4402074691960724212) {
   out_4402074691960724212[0] = 0;
   out_4402074691960724212[1] = 9.8100000000000005*cos(state[1]);
   out_4402074691960724212[2] = 0;
   out_4402074691960724212[3] = 0;
   out_4402074691960724212[4] = -state[8];
   out_4402074691960724212[5] = state[7];
   out_4402074691960724212[6] = 0;
   out_4402074691960724212[7] = state[5];
   out_4402074691960724212[8] = -state[4];
   out_4402074691960724212[9] = 0;
   out_4402074691960724212[10] = 0;
   out_4402074691960724212[11] = 0;
   out_4402074691960724212[12] = 1;
   out_4402074691960724212[13] = 0;
   out_4402074691960724212[14] = 0;
   out_4402074691960724212[15] = 1;
   out_4402074691960724212[16] = 0;
   out_4402074691960724212[17] = 0;
   out_4402074691960724212[18] = -9.8100000000000005*cos(state[0])*cos(state[1]);
   out_4402074691960724212[19] = 9.8100000000000005*sin(state[0])*sin(state[1]);
   out_4402074691960724212[20] = 0;
   out_4402074691960724212[21] = state[8];
   out_4402074691960724212[22] = 0;
   out_4402074691960724212[23] = -state[6];
   out_4402074691960724212[24] = -state[5];
   out_4402074691960724212[25] = 0;
   out_4402074691960724212[26] = state[3];
   out_4402074691960724212[27] = 0;
   out_4402074691960724212[28] = 0;
   out_4402074691960724212[29] = 0;
   out_4402074691960724212[30] = 0;
   out_4402074691960724212[31] = 1;
   out_4402074691960724212[32] = 0;
   out_4402074691960724212[33] = 0;
   out_4402074691960724212[34] = 1;
   out_4402074691960724212[35] = 0;
   out_4402074691960724212[36] = 9.8100000000000005*sin(state[0])*cos(state[1]);
   out_4402074691960724212[37] = 9.8100000000000005*sin(state[1])*cos(state[0]);
   out_4402074691960724212[38] = 0;
   out_4402074691960724212[39] = -state[7];
   out_4402074691960724212[40] = state[6];
   out_4402074691960724212[41] = 0;
   out_4402074691960724212[42] = state[4];
   out_4402074691960724212[43] = -state[3];
   out_4402074691960724212[44] = 0;
   out_4402074691960724212[45] = 0;
   out_4402074691960724212[46] = 0;
   out_4402074691960724212[47] = 0;
   out_4402074691960724212[48] = 0;
   out_4402074691960724212[49] = 0;
   out_4402074691960724212[50] = 1;
   out_4402074691960724212[51] = 0;
   out_4402074691960724212[52] = 0;
   out_4402074691960724212[53] = 1;
}
void h_13(double *state, double *unused, double *out_1875809523738481941) {
   out_1875809523738481941[0] = state[3];
   out_1875809523738481941[1] = state[4];
   out_1875809523738481941[2] = state[5];
}
void H_13(double *state, double *unused, double *out_8510232848022205042) {
   out_8510232848022205042[0] = 0;
   out_8510232848022205042[1] = 0;
   out_8510232848022205042[2] = 0;
   out_8510232848022205042[3] = 1;
   out_8510232848022205042[4] = 0;
   out_8510232848022205042[5] = 0;
   out_8510232848022205042[6] = 0;
   out_8510232848022205042[7] = 0;
   out_8510232848022205042[8] = 0;
   out_8510232848022205042[9] = 0;
   out_8510232848022205042[10] = 0;
   out_8510232848022205042[11] = 0;
   out_8510232848022205042[12] = 0;
   out_8510232848022205042[13] = 0;
   out_8510232848022205042[14] = 0;
   out_8510232848022205042[15] = 0;
   out_8510232848022205042[16] = 0;
   out_8510232848022205042[17] = 0;
   out_8510232848022205042[18] = 0;
   out_8510232848022205042[19] = 0;
   out_8510232848022205042[20] = 0;
   out_8510232848022205042[21] = 0;
   out_8510232848022205042[22] = 1;
   out_8510232848022205042[23] = 0;
   out_8510232848022205042[24] = 0;
   out_8510232848022205042[25] = 0;
   out_8510232848022205042[26] = 0;
   out_8510232848022205042[27] = 0;
   out_8510232848022205042[28] = 0;
   out_8510232848022205042[29] = 0;
   out_8510232848022205042[30] = 0;
   out_8510232848022205042[31] = 0;
   out_8510232848022205042[32] = 0;
   out_8510232848022205042[33] = 0;
   out_8510232848022205042[34] = 0;
   out_8510232848022205042[35] = 0;
   out_8510232848022205042[36] = 0;
   out_8510232848022205042[37] = 0;
   out_8510232848022205042[38] = 0;
   out_8510232848022205042[39] = 0;
   out_8510232848022205042[40] = 0;
   out_8510232848022205042[41] = 1;
   out_8510232848022205042[42] = 0;
   out_8510232848022205042[43] = 0;
   out_8510232848022205042[44] = 0;
   out_8510232848022205042[45] = 0;
   out_8510232848022205042[46] = 0;
   out_8510232848022205042[47] = 0;
   out_8510232848022205042[48] = 0;
   out_8510232848022205042[49] = 0;
   out_8510232848022205042[50] = 0;
   out_8510232848022205042[51] = 0;
   out_8510232848022205042[52] = 0;
   out_8510232848022205042[53] = 0;
}
void h_14(double *state, double *unused, double *out_6629407186403003819) {
   out_6629407186403003819[0] = state[6];
   out_6629407186403003819[1] = state[7];
   out_6629407186403003819[2] = state[8];
}
void H_14(double *state, double *unused, double *out_7759265817015053314) {
   out_7759265817015053314[0] = 0;
   out_7759265817015053314[1] = 0;
   out_7759265817015053314[2] = 0;
   out_7759265817015053314[3] = 0;
   out_7759265817015053314[4] = 0;
   out_7759265817015053314[5] = 0;
   out_7759265817015053314[6] = 1;
   out_7759265817015053314[7] = 0;
   out_7759265817015053314[8] = 0;
   out_7759265817015053314[9] = 0;
   out_7759265817015053314[10] = 0;
   out_7759265817015053314[11] = 0;
   out_7759265817015053314[12] = 0;
   out_7759265817015053314[13] = 0;
   out_7759265817015053314[14] = 0;
   out_7759265817015053314[15] = 0;
   out_7759265817015053314[16] = 0;
   out_7759265817015053314[17] = 0;
   out_7759265817015053314[18] = 0;
   out_7759265817015053314[19] = 0;
   out_7759265817015053314[20] = 0;
   out_7759265817015053314[21] = 0;
   out_7759265817015053314[22] = 0;
   out_7759265817015053314[23] = 0;
   out_7759265817015053314[24] = 0;
   out_7759265817015053314[25] = 1;
   out_7759265817015053314[26] = 0;
   out_7759265817015053314[27] = 0;
   out_7759265817015053314[28] = 0;
   out_7759265817015053314[29] = 0;
   out_7759265817015053314[30] = 0;
   out_7759265817015053314[31] = 0;
   out_7759265817015053314[32] = 0;
   out_7759265817015053314[33] = 0;
   out_7759265817015053314[34] = 0;
   out_7759265817015053314[35] = 0;
   out_7759265817015053314[36] = 0;
   out_7759265817015053314[37] = 0;
   out_7759265817015053314[38] = 0;
   out_7759265817015053314[39] = 0;
   out_7759265817015053314[40] = 0;
   out_7759265817015053314[41] = 0;
   out_7759265817015053314[42] = 0;
   out_7759265817015053314[43] = 0;
   out_7759265817015053314[44] = 1;
   out_7759265817015053314[45] = 0;
   out_7759265817015053314[46] = 0;
   out_7759265817015053314[47] = 0;
   out_7759265817015053314[48] = 0;
   out_7759265817015053314[49] = 0;
   out_7759265817015053314[50] = 0;
   out_7759265817015053314[51] = 0;
   out_7759265817015053314[52] = 0;
   out_7759265817015053314[53] = 0;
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

void pose_update_4(double *in_x, double *in_P, double *in_z, double *in_R, double *in_ea) {
  update<3, 3, 0>(in_x, in_P, h_4, H_4, NULL, in_z, in_R, in_ea, MAHA_THRESH_4);
}
void pose_update_10(double *in_x, double *in_P, double *in_z, double *in_R, double *in_ea) {
  update<3, 3, 0>(in_x, in_P, h_10, H_10, NULL, in_z, in_R, in_ea, MAHA_THRESH_10);
}
void pose_update_13(double *in_x, double *in_P, double *in_z, double *in_R, double *in_ea) {
  update<3, 3, 0>(in_x, in_P, h_13, H_13, NULL, in_z, in_R, in_ea, MAHA_THRESH_13);
}
void pose_update_14(double *in_x, double *in_P, double *in_z, double *in_R, double *in_ea) {
  update<3, 3, 0>(in_x, in_P, h_14, H_14, NULL, in_z, in_R, in_ea, MAHA_THRESH_14);
}
void pose_err_fun(double *nom_x, double *delta_x, double *out_4726641541494549759) {
  err_fun(nom_x, delta_x, out_4726641541494549759);
}
void pose_inv_err_fun(double *nom_x, double *true_x, double *out_7293316936982710781) {
  inv_err_fun(nom_x, true_x, out_7293316936982710781);
}
void pose_H_mod_fun(double *state, double *out_5874424866602579122) {
  H_mod_fun(state, out_5874424866602579122);
}
void pose_f_fun(double *state, double dt, double *out_6968672456728196895) {
  f_fun(state,  dt, out_6968672456728196895);
}
void pose_F_fun(double *state, double dt, double *out_6359796760809157733) {
  F_fun(state,  dt, out_6359796760809157733);
}
void pose_h_4(double *state, double *unused, double *out_2763437836033886306) {
  h_4(state, unused, out_2763437836033886306);
}
void pose_H_4(double *state, double *unused, double *out_4676477384719681018) {
  H_4(state, unused, out_4676477384719681018);
}
void pose_h_10(double *state, double *unused, double *out_6086571954593183259) {
  h_10(state, unused, out_6086571954593183259);
}
void pose_H_10(double *state, double *unused, double *out_4402074691960724212) {
  H_10(state, unused, out_4402074691960724212);
}
void pose_h_13(double *state, double *unused, double *out_1875809523738481941) {
  h_13(state, unused, out_1875809523738481941);
}
void pose_H_13(double *state, double *unused, double *out_8510232848022205042) {
  H_13(state, unused, out_8510232848022205042);
}
void pose_h_14(double *state, double *unused, double *out_6629407186403003819) {
  h_14(state, unused, out_6629407186403003819);
}
void pose_H_14(double *state, double *unused, double *out_7759265817015053314) {
  H_14(state, unused, out_7759265817015053314);
}
void pose_predict(double *in_x, double *in_P, double *in_Q, double dt) {
  predict(in_x, in_P, in_Q, dt);
}
}

const EKF pose = {
  .name = "pose",
  .kinds = { 4, 10, 13, 14 },
  .feature_kinds = {  },
  .f_fun = pose_f_fun,
  .F_fun = pose_F_fun,
  .err_fun = pose_err_fun,
  .inv_err_fun = pose_inv_err_fun,
  .H_mod_fun = pose_H_mod_fun,
  .predict = pose_predict,
  .hs = {
    { 4, pose_h_4 },
    { 10, pose_h_10 },
    { 13, pose_h_13 },
    { 14, pose_h_14 },
  },
  .Hs = {
    { 4, pose_H_4 },
    { 10, pose_H_10 },
    { 13, pose_H_13 },
    { 14, pose_H_14 },
  },
  .updates = {
    { 4, pose_update_4 },
    { 10, pose_update_10 },
    { 13, pose_update_13 },
    { 14, pose_update_14 },
  },
  .Hes = {
  },
  .sets = {
  },
  .extra_routines = {
  },
};

ekf_lib_init(pose)
