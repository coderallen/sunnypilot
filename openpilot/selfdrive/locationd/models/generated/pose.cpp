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
void err_fun(double *nom_x, double *delta_x, double *out_997014461950394097) {
   out_997014461950394097[0] = delta_x[0] + nom_x[0];
   out_997014461950394097[1] = delta_x[1] + nom_x[1];
   out_997014461950394097[2] = delta_x[2] + nom_x[2];
   out_997014461950394097[3] = delta_x[3] + nom_x[3];
   out_997014461950394097[4] = delta_x[4] + nom_x[4];
   out_997014461950394097[5] = delta_x[5] + nom_x[5];
   out_997014461950394097[6] = delta_x[6] + nom_x[6];
   out_997014461950394097[7] = delta_x[7] + nom_x[7];
   out_997014461950394097[8] = delta_x[8] + nom_x[8];
   out_997014461950394097[9] = delta_x[9] + nom_x[9];
   out_997014461950394097[10] = delta_x[10] + nom_x[10];
   out_997014461950394097[11] = delta_x[11] + nom_x[11];
   out_997014461950394097[12] = delta_x[12] + nom_x[12];
   out_997014461950394097[13] = delta_x[13] + nom_x[13];
   out_997014461950394097[14] = delta_x[14] + nom_x[14];
   out_997014461950394097[15] = delta_x[15] + nom_x[15];
   out_997014461950394097[16] = delta_x[16] + nom_x[16];
   out_997014461950394097[17] = delta_x[17] + nom_x[17];
}
void inv_err_fun(double *nom_x, double *true_x, double *out_6353800123876029529) {
   out_6353800123876029529[0] = -nom_x[0] + true_x[0];
   out_6353800123876029529[1] = -nom_x[1] + true_x[1];
   out_6353800123876029529[2] = -nom_x[2] + true_x[2];
   out_6353800123876029529[3] = -nom_x[3] + true_x[3];
   out_6353800123876029529[4] = -nom_x[4] + true_x[4];
   out_6353800123876029529[5] = -nom_x[5] + true_x[5];
   out_6353800123876029529[6] = -nom_x[6] + true_x[6];
   out_6353800123876029529[7] = -nom_x[7] + true_x[7];
   out_6353800123876029529[8] = -nom_x[8] + true_x[8];
   out_6353800123876029529[9] = -nom_x[9] + true_x[9];
   out_6353800123876029529[10] = -nom_x[10] + true_x[10];
   out_6353800123876029529[11] = -nom_x[11] + true_x[11];
   out_6353800123876029529[12] = -nom_x[12] + true_x[12];
   out_6353800123876029529[13] = -nom_x[13] + true_x[13];
   out_6353800123876029529[14] = -nom_x[14] + true_x[14];
   out_6353800123876029529[15] = -nom_x[15] + true_x[15];
   out_6353800123876029529[16] = -nom_x[16] + true_x[16];
   out_6353800123876029529[17] = -nom_x[17] + true_x[17];
}
void H_mod_fun(double *state, double *out_3424902227471290975) {
   out_3424902227471290975[0] = 1.0;
   out_3424902227471290975[1] = 0.0;
   out_3424902227471290975[2] = 0.0;
   out_3424902227471290975[3] = 0.0;
   out_3424902227471290975[4] = 0.0;
   out_3424902227471290975[5] = 0.0;
   out_3424902227471290975[6] = 0.0;
   out_3424902227471290975[7] = 0.0;
   out_3424902227471290975[8] = 0.0;
   out_3424902227471290975[9] = 0.0;
   out_3424902227471290975[10] = 0.0;
   out_3424902227471290975[11] = 0.0;
   out_3424902227471290975[12] = 0.0;
   out_3424902227471290975[13] = 0.0;
   out_3424902227471290975[14] = 0.0;
   out_3424902227471290975[15] = 0.0;
   out_3424902227471290975[16] = 0.0;
   out_3424902227471290975[17] = 0.0;
   out_3424902227471290975[18] = 0.0;
   out_3424902227471290975[19] = 1.0;
   out_3424902227471290975[20] = 0.0;
   out_3424902227471290975[21] = 0.0;
   out_3424902227471290975[22] = 0.0;
   out_3424902227471290975[23] = 0.0;
   out_3424902227471290975[24] = 0.0;
   out_3424902227471290975[25] = 0.0;
   out_3424902227471290975[26] = 0.0;
   out_3424902227471290975[27] = 0.0;
   out_3424902227471290975[28] = 0.0;
   out_3424902227471290975[29] = 0.0;
   out_3424902227471290975[30] = 0.0;
   out_3424902227471290975[31] = 0.0;
   out_3424902227471290975[32] = 0.0;
   out_3424902227471290975[33] = 0.0;
   out_3424902227471290975[34] = 0.0;
   out_3424902227471290975[35] = 0.0;
   out_3424902227471290975[36] = 0.0;
   out_3424902227471290975[37] = 0.0;
   out_3424902227471290975[38] = 1.0;
   out_3424902227471290975[39] = 0.0;
   out_3424902227471290975[40] = 0.0;
   out_3424902227471290975[41] = 0.0;
   out_3424902227471290975[42] = 0.0;
   out_3424902227471290975[43] = 0.0;
   out_3424902227471290975[44] = 0.0;
   out_3424902227471290975[45] = 0.0;
   out_3424902227471290975[46] = 0.0;
   out_3424902227471290975[47] = 0.0;
   out_3424902227471290975[48] = 0.0;
   out_3424902227471290975[49] = 0.0;
   out_3424902227471290975[50] = 0.0;
   out_3424902227471290975[51] = 0.0;
   out_3424902227471290975[52] = 0.0;
   out_3424902227471290975[53] = 0.0;
   out_3424902227471290975[54] = 0.0;
   out_3424902227471290975[55] = 0.0;
   out_3424902227471290975[56] = 0.0;
   out_3424902227471290975[57] = 1.0;
   out_3424902227471290975[58] = 0.0;
   out_3424902227471290975[59] = 0.0;
   out_3424902227471290975[60] = 0.0;
   out_3424902227471290975[61] = 0.0;
   out_3424902227471290975[62] = 0.0;
   out_3424902227471290975[63] = 0.0;
   out_3424902227471290975[64] = 0.0;
   out_3424902227471290975[65] = 0.0;
   out_3424902227471290975[66] = 0.0;
   out_3424902227471290975[67] = 0.0;
   out_3424902227471290975[68] = 0.0;
   out_3424902227471290975[69] = 0.0;
   out_3424902227471290975[70] = 0.0;
   out_3424902227471290975[71] = 0.0;
   out_3424902227471290975[72] = 0.0;
   out_3424902227471290975[73] = 0.0;
   out_3424902227471290975[74] = 0.0;
   out_3424902227471290975[75] = 0.0;
   out_3424902227471290975[76] = 1.0;
   out_3424902227471290975[77] = 0.0;
   out_3424902227471290975[78] = 0.0;
   out_3424902227471290975[79] = 0.0;
   out_3424902227471290975[80] = 0.0;
   out_3424902227471290975[81] = 0.0;
   out_3424902227471290975[82] = 0.0;
   out_3424902227471290975[83] = 0.0;
   out_3424902227471290975[84] = 0.0;
   out_3424902227471290975[85] = 0.0;
   out_3424902227471290975[86] = 0.0;
   out_3424902227471290975[87] = 0.0;
   out_3424902227471290975[88] = 0.0;
   out_3424902227471290975[89] = 0.0;
   out_3424902227471290975[90] = 0.0;
   out_3424902227471290975[91] = 0.0;
   out_3424902227471290975[92] = 0.0;
   out_3424902227471290975[93] = 0.0;
   out_3424902227471290975[94] = 0.0;
   out_3424902227471290975[95] = 1.0;
   out_3424902227471290975[96] = 0.0;
   out_3424902227471290975[97] = 0.0;
   out_3424902227471290975[98] = 0.0;
   out_3424902227471290975[99] = 0.0;
   out_3424902227471290975[100] = 0.0;
   out_3424902227471290975[101] = 0.0;
   out_3424902227471290975[102] = 0.0;
   out_3424902227471290975[103] = 0.0;
   out_3424902227471290975[104] = 0.0;
   out_3424902227471290975[105] = 0.0;
   out_3424902227471290975[106] = 0.0;
   out_3424902227471290975[107] = 0.0;
   out_3424902227471290975[108] = 0.0;
   out_3424902227471290975[109] = 0.0;
   out_3424902227471290975[110] = 0.0;
   out_3424902227471290975[111] = 0.0;
   out_3424902227471290975[112] = 0.0;
   out_3424902227471290975[113] = 0.0;
   out_3424902227471290975[114] = 1.0;
   out_3424902227471290975[115] = 0.0;
   out_3424902227471290975[116] = 0.0;
   out_3424902227471290975[117] = 0.0;
   out_3424902227471290975[118] = 0.0;
   out_3424902227471290975[119] = 0.0;
   out_3424902227471290975[120] = 0.0;
   out_3424902227471290975[121] = 0.0;
   out_3424902227471290975[122] = 0.0;
   out_3424902227471290975[123] = 0.0;
   out_3424902227471290975[124] = 0.0;
   out_3424902227471290975[125] = 0.0;
   out_3424902227471290975[126] = 0.0;
   out_3424902227471290975[127] = 0.0;
   out_3424902227471290975[128] = 0.0;
   out_3424902227471290975[129] = 0.0;
   out_3424902227471290975[130] = 0.0;
   out_3424902227471290975[131] = 0.0;
   out_3424902227471290975[132] = 0.0;
   out_3424902227471290975[133] = 1.0;
   out_3424902227471290975[134] = 0.0;
   out_3424902227471290975[135] = 0.0;
   out_3424902227471290975[136] = 0.0;
   out_3424902227471290975[137] = 0.0;
   out_3424902227471290975[138] = 0.0;
   out_3424902227471290975[139] = 0.0;
   out_3424902227471290975[140] = 0.0;
   out_3424902227471290975[141] = 0.0;
   out_3424902227471290975[142] = 0.0;
   out_3424902227471290975[143] = 0.0;
   out_3424902227471290975[144] = 0.0;
   out_3424902227471290975[145] = 0.0;
   out_3424902227471290975[146] = 0.0;
   out_3424902227471290975[147] = 0.0;
   out_3424902227471290975[148] = 0.0;
   out_3424902227471290975[149] = 0.0;
   out_3424902227471290975[150] = 0.0;
   out_3424902227471290975[151] = 0.0;
   out_3424902227471290975[152] = 1.0;
   out_3424902227471290975[153] = 0.0;
   out_3424902227471290975[154] = 0.0;
   out_3424902227471290975[155] = 0.0;
   out_3424902227471290975[156] = 0.0;
   out_3424902227471290975[157] = 0.0;
   out_3424902227471290975[158] = 0.0;
   out_3424902227471290975[159] = 0.0;
   out_3424902227471290975[160] = 0.0;
   out_3424902227471290975[161] = 0.0;
   out_3424902227471290975[162] = 0.0;
   out_3424902227471290975[163] = 0.0;
   out_3424902227471290975[164] = 0.0;
   out_3424902227471290975[165] = 0.0;
   out_3424902227471290975[166] = 0.0;
   out_3424902227471290975[167] = 0.0;
   out_3424902227471290975[168] = 0.0;
   out_3424902227471290975[169] = 0.0;
   out_3424902227471290975[170] = 0.0;
   out_3424902227471290975[171] = 1.0;
   out_3424902227471290975[172] = 0.0;
   out_3424902227471290975[173] = 0.0;
   out_3424902227471290975[174] = 0.0;
   out_3424902227471290975[175] = 0.0;
   out_3424902227471290975[176] = 0.0;
   out_3424902227471290975[177] = 0.0;
   out_3424902227471290975[178] = 0.0;
   out_3424902227471290975[179] = 0.0;
   out_3424902227471290975[180] = 0.0;
   out_3424902227471290975[181] = 0.0;
   out_3424902227471290975[182] = 0.0;
   out_3424902227471290975[183] = 0.0;
   out_3424902227471290975[184] = 0.0;
   out_3424902227471290975[185] = 0.0;
   out_3424902227471290975[186] = 0.0;
   out_3424902227471290975[187] = 0.0;
   out_3424902227471290975[188] = 0.0;
   out_3424902227471290975[189] = 0.0;
   out_3424902227471290975[190] = 1.0;
   out_3424902227471290975[191] = 0.0;
   out_3424902227471290975[192] = 0.0;
   out_3424902227471290975[193] = 0.0;
   out_3424902227471290975[194] = 0.0;
   out_3424902227471290975[195] = 0.0;
   out_3424902227471290975[196] = 0.0;
   out_3424902227471290975[197] = 0.0;
   out_3424902227471290975[198] = 0.0;
   out_3424902227471290975[199] = 0.0;
   out_3424902227471290975[200] = 0.0;
   out_3424902227471290975[201] = 0.0;
   out_3424902227471290975[202] = 0.0;
   out_3424902227471290975[203] = 0.0;
   out_3424902227471290975[204] = 0.0;
   out_3424902227471290975[205] = 0.0;
   out_3424902227471290975[206] = 0.0;
   out_3424902227471290975[207] = 0.0;
   out_3424902227471290975[208] = 0.0;
   out_3424902227471290975[209] = 1.0;
   out_3424902227471290975[210] = 0.0;
   out_3424902227471290975[211] = 0.0;
   out_3424902227471290975[212] = 0.0;
   out_3424902227471290975[213] = 0.0;
   out_3424902227471290975[214] = 0.0;
   out_3424902227471290975[215] = 0.0;
   out_3424902227471290975[216] = 0.0;
   out_3424902227471290975[217] = 0.0;
   out_3424902227471290975[218] = 0.0;
   out_3424902227471290975[219] = 0.0;
   out_3424902227471290975[220] = 0.0;
   out_3424902227471290975[221] = 0.0;
   out_3424902227471290975[222] = 0.0;
   out_3424902227471290975[223] = 0.0;
   out_3424902227471290975[224] = 0.0;
   out_3424902227471290975[225] = 0.0;
   out_3424902227471290975[226] = 0.0;
   out_3424902227471290975[227] = 0.0;
   out_3424902227471290975[228] = 1.0;
   out_3424902227471290975[229] = 0.0;
   out_3424902227471290975[230] = 0.0;
   out_3424902227471290975[231] = 0.0;
   out_3424902227471290975[232] = 0.0;
   out_3424902227471290975[233] = 0.0;
   out_3424902227471290975[234] = 0.0;
   out_3424902227471290975[235] = 0.0;
   out_3424902227471290975[236] = 0.0;
   out_3424902227471290975[237] = 0.0;
   out_3424902227471290975[238] = 0.0;
   out_3424902227471290975[239] = 0.0;
   out_3424902227471290975[240] = 0.0;
   out_3424902227471290975[241] = 0.0;
   out_3424902227471290975[242] = 0.0;
   out_3424902227471290975[243] = 0.0;
   out_3424902227471290975[244] = 0.0;
   out_3424902227471290975[245] = 0.0;
   out_3424902227471290975[246] = 0.0;
   out_3424902227471290975[247] = 1.0;
   out_3424902227471290975[248] = 0.0;
   out_3424902227471290975[249] = 0.0;
   out_3424902227471290975[250] = 0.0;
   out_3424902227471290975[251] = 0.0;
   out_3424902227471290975[252] = 0.0;
   out_3424902227471290975[253] = 0.0;
   out_3424902227471290975[254] = 0.0;
   out_3424902227471290975[255] = 0.0;
   out_3424902227471290975[256] = 0.0;
   out_3424902227471290975[257] = 0.0;
   out_3424902227471290975[258] = 0.0;
   out_3424902227471290975[259] = 0.0;
   out_3424902227471290975[260] = 0.0;
   out_3424902227471290975[261] = 0.0;
   out_3424902227471290975[262] = 0.0;
   out_3424902227471290975[263] = 0.0;
   out_3424902227471290975[264] = 0.0;
   out_3424902227471290975[265] = 0.0;
   out_3424902227471290975[266] = 1.0;
   out_3424902227471290975[267] = 0.0;
   out_3424902227471290975[268] = 0.0;
   out_3424902227471290975[269] = 0.0;
   out_3424902227471290975[270] = 0.0;
   out_3424902227471290975[271] = 0.0;
   out_3424902227471290975[272] = 0.0;
   out_3424902227471290975[273] = 0.0;
   out_3424902227471290975[274] = 0.0;
   out_3424902227471290975[275] = 0.0;
   out_3424902227471290975[276] = 0.0;
   out_3424902227471290975[277] = 0.0;
   out_3424902227471290975[278] = 0.0;
   out_3424902227471290975[279] = 0.0;
   out_3424902227471290975[280] = 0.0;
   out_3424902227471290975[281] = 0.0;
   out_3424902227471290975[282] = 0.0;
   out_3424902227471290975[283] = 0.0;
   out_3424902227471290975[284] = 0.0;
   out_3424902227471290975[285] = 1.0;
   out_3424902227471290975[286] = 0.0;
   out_3424902227471290975[287] = 0.0;
   out_3424902227471290975[288] = 0.0;
   out_3424902227471290975[289] = 0.0;
   out_3424902227471290975[290] = 0.0;
   out_3424902227471290975[291] = 0.0;
   out_3424902227471290975[292] = 0.0;
   out_3424902227471290975[293] = 0.0;
   out_3424902227471290975[294] = 0.0;
   out_3424902227471290975[295] = 0.0;
   out_3424902227471290975[296] = 0.0;
   out_3424902227471290975[297] = 0.0;
   out_3424902227471290975[298] = 0.0;
   out_3424902227471290975[299] = 0.0;
   out_3424902227471290975[300] = 0.0;
   out_3424902227471290975[301] = 0.0;
   out_3424902227471290975[302] = 0.0;
   out_3424902227471290975[303] = 0.0;
   out_3424902227471290975[304] = 1.0;
   out_3424902227471290975[305] = 0.0;
   out_3424902227471290975[306] = 0.0;
   out_3424902227471290975[307] = 0.0;
   out_3424902227471290975[308] = 0.0;
   out_3424902227471290975[309] = 0.0;
   out_3424902227471290975[310] = 0.0;
   out_3424902227471290975[311] = 0.0;
   out_3424902227471290975[312] = 0.0;
   out_3424902227471290975[313] = 0.0;
   out_3424902227471290975[314] = 0.0;
   out_3424902227471290975[315] = 0.0;
   out_3424902227471290975[316] = 0.0;
   out_3424902227471290975[317] = 0.0;
   out_3424902227471290975[318] = 0.0;
   out_3424902227471290975[319] = 0.0;
   out_3424902227471290975[320] = 0.0;
   out_3424902227471290975[321] = 0.0;
   out_3424902227471290975[322] = 0.0;
   out_3424902227471290975[323] = 1.0;
}
void f_fun(double *state, double dt, double *out_6127419031156869083) {
   out_6127419031156869083[0] = atan2((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) - (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) + sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), -(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]));
   out_6127419031156869083[1] = asin(sin(dt*state[7])*cos(state[0])*cos(state[1]) - sin(dt*state[8])*sin(state[0])*cos(dt*state[7])*cos(state[1]) + sin(state[1])*cos(dt*state[7])*cos(dt*state[8]));
   out_6127419031156869083[2] = atan2(-(-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]), -(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]));
   out_6127419031156869083[3] = dt*state[12] + state[3];
   out_6127419031156869083[4] = dt*state[13] + state[4];
   out_6127419031156869083[5] = dt*state[14] + state[5];
   out_6127419031156869083[6] = state[6];
   out_6127419031156869083[7] = state[7];
   out_6127419031156869083[8] = state[8];
   out_6127419031156869083[9] = state[9];
   out_6127419031156869083[10] = state[10];
   out_6127419031156869083[11] = state[11];
   out_6127419031156869083[12] = state[12];
   out_6127419031156869083[13] = state[13];
   out_6127419031156869083[14] = state[14];
   out_6127419031156869083[15] = state[15];
   out_6127419031156869083[16] = state[16];
   out_6127419031156869083[17] = state[17];
}
void F_fun(double *state, double dt, double *out_7014670293275445505) {
   out_7014670293275445505[0] = ((-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*cos(state[0])*cos(state[1]) - sin(state[0])*cos(dt*state[6])*cos(dt*state[7])*cos(state[1]))*(-(sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) + (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) - sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]))/(pow(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2) + pow((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) - (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) + sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2)) + ((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*cos(state[0])*cos(state[1]) - sin(dt*state[6])*sin(state[0])*cos(dt*state[7])*cos(state[1]))*(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]))/(pow(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2) + pow((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) - (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) + sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2));
   out_7014670293275445505[1] = ((-sin(dt*state[6])*sin(dt*state[8]) - sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*cos(state[1]) - (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*sin(state[1]) - sin(state[1])*cos(dt*state[6])*cos(dt*state[7])*cos(state[0]))*(-(sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) + (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) - sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]))/(pow(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2) + pow((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) - (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) + sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2)) + (-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]))*(-(sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*sin(state[1]) + (-sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) + sin(dt*state[8])*cos(dt*state[6]))*cos(state[1]) - sin(dt*state[6])*sin(state[1])*cos(dt*state[7])*cos(state[0]))/(pow(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2) + pow((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) - (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) + sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2));
   out_7014670293275445505[2] = 0;
   out_7014670293275445505[3] = 0;
   out_7014670293275445505[4] = 0;
   out_7014670293275445505[5] = 0;
   out_7014670293275445505[6] = (-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]))*(dt*cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]) + (-dt*sin(dt*state[6])*sin(dt*state[8]) - dt*sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-dt*sin(dt*state[6])*cos(dt*state[8]) + dt*sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]))/(pow(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2) + pow((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) - (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) + sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2)) + (-(sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) + (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) - sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]))*(-dt*sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]) + (-dt*sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) - dt*cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) + (dt*sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - dt*sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]))/(pow(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2) + pow((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) - (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) + sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2));
   out_7014670293275445505[7] = (-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]))*(-dt*sin(dt*state[6])*sin(dt*state[7])*cos(state[0])*cos(state[1]) + dt*sin(dt*state[6])*sin(dt*state[8])*sin(state[0])*cos(dt*state[7])*cos(state[1]) - dt*sin(dt*state[6])*sin(state[1])*cos(dt*state[7])*cos(dt*state[8]))/(pow(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2) + pow((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) - (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) + sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2)) + (-(sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) + (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) - sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]))*(-dt*sin(dt*state[7])*cos(dt*state[6])*cos(state[0])*cos(state[1]) + dt*sin(dt*state[8])*sin(state[0])*cos(dt*state[6])*cos(dt*state[7])*cos(state[1]) - dt*sin(state[1])*cos(dt*state[6])*cos(dt*state[7])*cos(dt*state[8]))/(pow(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2) + pow((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) - (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) + sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2));
   out_7014670293275445505[8] = ((dt*sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + dt*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (dt*sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - dt*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]))*(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]))/(pow(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2) + pow((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) - (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) + sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2)) + ((dt*sin(dt*state[6])*sin(dt*state[8]) + dt*sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) + (-dt*sin(dt*state[6])*cos(dt*state[8]) + dt*sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]))*(-(sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) + (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) - sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]))/(pow(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2) + pow((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) - (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) + sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2));
   out_7014670293275445505[9] = 0;
   out_7014670293275445505[10] = 0;
   out_7014670293275445505[11] = 0;
   out_7014670293275445505[12] = 0;
   out_7014670293275445505[13] = 0;
   out_7014670293275445505[14] = 0;
   out_7014670293275445505[15] = 0;
   out_7014670293275445505[16] = 0;
   out_7014670293275445505[17] = 0;
   out_7014670293275445505[18] = (-sin(dt*state[7])*sin(state[0])*cos(state[1]) - sin(dt*state[8])*cos(dt*state[7])*cos(state[0])*cos(state[1]))/sqrt(1 - pow(sin(dt*state[7])*cos(state[0])*cos(state[1]) - sin(dt*state[8])*sin(state[0])*cos(dt*state[7])*cos(state[1]) + sin(state[1])*cos(dt*state[7])*cos(dt*state[8]), 2));
   out_7014670293275445505[19] = (-sin(dt*state[7])*sin(state[1])*cos(state[0]) + sin(dt*state[8])*sin(state[0])*sin(state[1])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1]))/sqrt(1 - pow(sin(dt*state[7])*cos(state[0])*cos(state[1]) - sin(dt*state[8])*sin(state[0])*cos(dt*state[7])*cos(state[1]) + sin(state[1])*cos(dt*state[7])*cos(dt*state[8]), 2));
   out_7014670293275445505[20] = 0;
   out_7014670293275445505[21] = 0;
   out_7014670293275445505[22] = 0;
   out_7014670293275445505[23] = 0;
   out_7014670293275445505[24] = 0;
   out_7014670293275445505[25] = (dt*sin(dt*state[7])*sin(dt*state[8])*sin(state[0])*cos(state[1]) - dt*sin(dt*state[7])*sin(state[1])*cos(dt*state[8]) + dt*cos(dt*state[7])*cos(state[0])*cos(state[1]))/sqrt(1 - pow(sin(dt*state[7])*cos(state[0])*cos(state[1]) - sin(dt*state[8])*sin(state[0])*cos(dt*state[7])*cos(state[1]) + sin(state[1])*cos(dt*state[7])*cos(dt*state[8]), 2));
   out_7014670293275445505[26] = (-dt*sin(dt*state[8])*sin(state[1])*cos(dt*state[7]) - dt*sin(state[0])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]))/sqrt(1 - pow(sin(dt*state[7])*cos(state[0])*cos(state[1]) - sin(dt*state[8])*sin(state[0])*cos(dt*state[7])*cos(state[1]) + sin(state[1])*cos(dt*state[7])*cos(dt*state[8]), 2));
   out_7014670293275445505[27] = 0;
   out_7014670293275445505[28] = 0;
   out_7014670293275445505[29] = 0;
   out_7014670293275445505[30] = 0;
   out_7014670293275445505[31] = 0;
   out_7014670293275445505[32] = 0;
   out_7014670293275445505[33] = 0;
   out_7014670293275445505[34] = 0;
   out_7014670293275445505[35] = 0;
   out_7014670293275445505[36] = ((sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[7]))*((-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) - (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) - sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]))/(pow(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]), 2) + pow(-(-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]), 2)) + ((-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[7]))*(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]))/(pow(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]), 2) + pow(-(-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]), 2));
   out_7014670293275445505[37] = (-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]))*(-sin(dt*state[7])*sin(state[2])*cos(state[0])*cos(state[1]) + sin(dt*state[8])*sin(state[0])*sin(state[2])*cos(dt*state[7])*cos(state[1]) - sin(state[1])*sin(state[2])*cos(dt*state[7])*cos(dt*state[8]))/(pow(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]), 2) + pow(-(-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]), 2)) + ((-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) - (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) - sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]))*(-sin(dt*state[7])*cos(state[0])*cos(state[1])*cos(state[2]) + sin(dt*state[8])*sin(state[0])*cos(dt*state[7])*cos(state[1])*cos(state[2]) - sin(state[1])*cos(dt*state[7])*cos(dt*state[8])*cos(state[2]))/(pow(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]), 2) + pow(-(-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]), 2));
   out_7014670293275445505[38] = ((-sin(state[0])*sin(state[2]) - sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]))*(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]))/(pow(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]), 2) + pow(-(-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]), 2)) + ((-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (-sin(state[0])*sin(state[1])*sin(state[2]) - cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) - sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]))*((-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) - (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) - sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]))/(pow(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]), 2) + pow(-(-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]), 2));
   out_7014670293275445505[39] = 0;
   out_7014670293275445505[40] = 0;
   out_7014670293275445505[41] = 0;
   out_7014670293275445505[42] = 0;
   out_7014670293275445505[43] = (-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]))*(dt*(sin(state[0])*cos(state[2]) - sin(state[1])*sin(state[2])*cos(state[0]))*cos(dt*state[7]) - dt*(sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[7])*sin(dt*state[8]) - dt*sin(dt*state[7])*sin(state[2])*cos(dt*state[8])*cos(state[1]))/(pow(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]), 2) + pow(-(-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]), 2)) + ((-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) - (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) - sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]))*(dt*(-sin(state[0])*sin(state[2]) - sin(state[1])*cos(state[0])*cos(state[2]))*cos(dt*state[7]) - dt*(sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[7])*sin(dt*state[8]) - dt*sin(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]))/(pow(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]), 2) + pow(-(-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]), 2));
   out_7014670293275445505[44] = (dt*(sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*cos(dt*state[7])*cos(dt*state[8]) - dt*sin(dt*state[8])*sin(state[2])*cos(dt*state[7])*cos(state[1]))*(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]))/(pow(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]), 2) + pow(-(-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]), 2)) + (dt*(sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*cos(dt*state[7])*cos(dt*state[8]) - dt*sin(dt*state[8])*cos(dt*state[7])*cos(state[1])*cos(state[2]))*((-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) - (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) - sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]))/(pow(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]), 2) + pow(-(-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]), 2));
   out_7014670293275445505[45] = 0;
   out_7014670293275445505[46] = 0;
   out_7014670293275445505[47] = 0;
   out_7014670293275445505[48] = 0;
   out_7014670293275445505[49] = 0;
   out_7014670293275445505[50] = 0;
   out_7014670293275445505[51] = 0;
   out_7014670293275445505[52] = 0;
   out_7014670293275445505[53] = 0;
   out_7014670293275445505[54] = 0;
   out_7014670293275445505[55] = 0;
   out_7014670293275445505[56] = 0;
   out_7014670293275445505[57] = 1;
   out_7014670293275445505[58] = 0;
   out_7014670293275445505[59] = 0;
   out_7014670293275445505[60] = 0;
   out_7014670293275445505[61] = 0;
   out_7014670293275445505[62] = 0;
   out_7014670293275445505[63] = 0;
   out_7014670293275445505[64] = 0;
   out_7014670293275445505[65] = 0;
   out_7014670293275445505[66] = dt;
   out_7014670293275445505[67] = 0;
   out_7014670293275445505[68] = 0;
   out_7014670293275445505[69] = 0;
   out_7014670293275445505[70] = 0;
   out_7014670293275445505[71] = 0;
   out_7014670293275445505[72] = 0;
   out_7014670293275445505[73] = 0;
   out_7014670293275445505[74] = 0;
   out_7014670293275445505[75] = 0;
   out_7014670293275445505[76] = 1;
   out_7014670293275445505[77] = 0;
   out_7014670293275445505[78] = 0;
   out_7014670293275445505[79] = 0;
   out_7014670293275445505[80] = 0;
   out_7014670293275445505[81] = 0;
   out_7014670293275445505[82] = 0;
   out_7014670293275445505[83] = 0;
   out_7014670293275445505[84] = 0;
   out_7014670293275445505[85] = dt;
   out_7014670293275445505[86] = 0;
   out_7014670293275445505[87] = 0;
   out_7014670293275445505[88] = 0;
   out_7014670293275445505[89] = 0;
   out_7014670293275445505[90] = 0;
   out_7014670293275445505[91] = 0;
   out_7014670293275445505[92] = 0;
   out_7014670293275445505[93] = 0;
   out_7014670293275445505[94] = 0;
   out_7014670293275445505[95] = 1;
   out_7014670293275445505[96] = 0;
   out_7014670293275445505[97] = 0;
   out_7014670293275445505[98] = 0;
   out_7014670293275445505[99] = 0;
   out_7014670293275445505[100] = 0;
   out_7014670293275445505[101] = 0;
   out_7014670293275445505[102] = 0;
   out_7014670293275445505[103] = 0;
   out_7014670293275445505[104] = dt;
   out_7014670293275445505[105] = 0;
   out_7014670293275445505[106] = 0;
   out_7014670293275445505[107] = 0;
   out_7014670293275445505[108] = 0;
   out_7014670293275445505[109] = 0;
   out_7014670293275445505[110] = 0;
   out_7014670293275445505[111] = 0;
   out_7014670293275445505[112] = 0;
   out_7014670293275445505[113] = 0;
   out_7014670293275445505[114] = 1;
   out_7014670293275445505[115] = 0;
   out_7014670293275445505[116] = 0;
   out_7014670293275445505[117] = 0;
   out_7014670293275445505[118] = 0;
   out_7014670293275445505[119] = 0;
   out_7014670293275445505[120] = 0;
   out_7014670293275445505[121] = 0;
   out_7014670293275445505[122] = 0;
   out_7014670293275445505[123] = 0;
   out_7014670293275445505[124] = 0;
   out_7014670293275445505[125] = 0;
   out_7014670293275445505[126] = 0;
   out_7014670293275445505[127] = 0;
   out_7014670293275445505[128] = 0;
   out_7014670293275445505[129] = 0;
   out_7014670293275445505[130] = 0;
   out_7014670293275445505[131] = 0;
   out_7014670293275445505[132] = 0;
   out_7014670293275445505[133] = 1;
   out_7014670293275445505[134] = 0;
   out_7014670293275445505[135] = 0;
   out_7014670293275445505[136] = 0;
   out_7014670293275445505[137] = 0;
   out_7014670293275445505[138] = 0;
   out_7014670293275445505[139] = 0;
   out_7014670293275445505[140] = 0;
   out_7014670293275445505[141] = 0;
   out_7014670293275445505[142] = 0;
   out_7014670293275445505[143] = 0;
   out_7014670293275445505[144] = 0;
   out_7014670293275445505[145] = 0;
   out_7014670293275445505[146] = 0;
   out_7014670293275445505[147] = 0;
   out_7014670293275445505[148] = 0;
   out_7014670293275445505[149] = 0;
   out_7014670293275445505[150] = 0;
   out_7014670293275445505[151] = 0;
   out_7014670293275445505[152] = 1;
   out_7014670293275445505[153] = 0;
   out_7014670293275445505[154] = 0;
   out_7014670293275445505[155] = 0;
   out_7014670293275445505[156] = 0;
   out_7014670293275445505[157] = 0;
   out_7014670293275445505[158] = 0;
   out_7014670293275445505[159] = 0;
   out_7014670293275445505[160] = 0;
   out_7014670293275445505[161] = 0;
   out_7014670293275445505[162] = 0;
   out_7014670293275445505[163] = 0;
   out_7014670293275445505[164] = 0;
   out_7014670293275445505[165] = 0;
   out_7014670293275445505[166] = 0;
   out_7014670293275445505[167] = 0;
   out_7014670293275445505[168] = 0;
   out_7014670293275445505[169] = 0;
   out_7014670293275445505[170] = 0;
   out_7014670293275445505[171] = 1;
   out_7014670293275445505[172] = 0;
   out_7014670293275445505[173] = 0;
   out_7014670293275445505[174] = 0;
   out_7014670293275445505[175] = 0;
   out_7014670293275445505[176] = 0;
   out_7014670293275445505[177] = 0;
   out_7014670293275445505[178] = 0;
   out_7014670293275445505[179] = 0;
   out_7014670293275445505[180] = 0;
   out_7014670293275445505[181] = 0;
   out_7014670293275445505[182] = 0;
   out_7014670293275445505[183] = 0;
   out_7014670293275445505[184] = 0;
   out_7014670293275445505[185] = 0;
   out_7014670293275445505[186] = 0;
   out_7014670293275445505[187] = 0;
   out_7014670293275445505[188] = 0;
   out_7014670293275445505[189] = 0;
   out_7014670293275445505[190] = 1;
   out_7014670293275445505[191] = 0;
   out_7014670293275445505[192] = 0;
   out_7014670293275445505[193] = 0;
   out_7014670293275445505[194] = 0;
   out_7014670293275445505[195] = 0;
   out_7014670293275445505[196] = 0;
   out_7014670293275445505[197] = 0;
   out_7014670293275445505[198] = 0;
   out_7014670293275445505[199] = 0;
   out_7014670293275445505[200] = 0;
   out_7014670293275445505[201] = 0;
   out_7014670293275445505[202] = 0;
   out_7014670293275445505[203] = 0;
   out_7014670293275445505[204] = 0;
   out_7014670293275445505[205] = 0;
   out_7014670293275445505[206] = 0;
   out_7014670293275445505[207] = 0;
   out_7014670293275445505[208] = 0;
   out_7014670293275445505[209] = 1;
   out_7014670293275445505[210] = 0;
   out_7014670293275445505[211] = 0;
   out_7014670293275445505[212] = 0;
   out_7014670293275445505[213] = 0;
   out_7014670293275445505[214] = 0;
   out_7014670293275445505[215] = 0;
   out_7014670293275445505[216] = 0;
   out_7014670293275445505[217] = 0;
   out_7014670293275445505[218] = 0;
   out_7014670293275445505[219] = 0;
   out_7014670293275445505[220] = 0;
   out_7014670293275445505[221] = 0;
   out_7014670293275445505[222] = 0;
   out_7014670293275445505[223] = 0;
   out_7014670293275445505[224] = 0;
   out_7014670293275445505[225] = 0;
   out_7014670293275445505[226] = 0;
   out_7014670293275445505[227] = 0;
   out_7014670293275445505[228] = 1;
   out_7014670293275445505[229] = 0;
   out_7014670293275445505[230] = 0;
   out_7014670293275445505[231] = 0;
   out_7014670293275445505[232] = 0;
   out_7014670293275445505[233] = 0;
   out_7014670293275445505[234] = 0;
   out_7014670293275445505[235] = 0;
   out_7014670293275445505[236] = 0;
   out_7014670293275445505[237] = 0;
   out_7014670293275445505[238] = 0;
   out_7014670293275445505[239] = 0;
   out_7014670293275445505[240] = 0;
   out_7014670293275445505[241] = 0;
   out_7014670293275445505[242] = 0;
   out_7014670293275445505[243] = 0;
   out_7014670293275445505[244] = 0;
   out_7014670293275445505[245] = 0;
   out_7014670293275445505[246] = 0;
   out_7014670293275445505[247] = 1;
   out_7014670293275445505[248] = 0;
   out_7014670293275445505[249] = 0;
   out_7014670293275445505[250] = 0;
   out_7014670293275445505[251] = 0;
   out_7014670293275445505[252] = 0;
   out_7014670293275445505[253] = 0;
   out_7014670293275445505[254] = 0;
   out_7014670293275445505[255] = 0;
   out_7014670293275445505[256] = 0;
   out_7014670293275445505[257] = 0;
   out_7014670293275445505[258] = 0;
   out_7014670293275445505[259] = 0;
   out_7014670293275445505[260] = 0;
   out_7014670293275445505[261] = 0;
   out_7014670293275445505[262] = 0;
   out_7014670293275445505[263] = 0;
   out_7014670293275445505[264] = 0;
   out_7014670293275445505[265] = 0;
   out_7014670293275445505[266] = 1;
   out_7014670293275445505[267] = 0;
   out_7014670293275445505[268] = 0;
   out_7014670293275445505[269] = 0;
   out_7014670293275445505[270] = 0;
   out_7014670293275445505[271] = 0;
   out_7014670293275445505[272] = 0;
   out_7014670293275445505[273] = 0;
   out_7014670293275445505[274] = 0;
   out_7014670293275445505[275] = 0;
   out_7014670293275445505[276] = 0;
   out_7014670293275445505[277] = 0;
   out_7014670293275445505[278] = 0;
   out_7014670293275445505[279] = 0;
   out_7014670293275445505[280] = 0;
   out_7014670293275445505[281] = 0;
   out_7014670293275445505[282] = 0;
   out_7014670293275445505[283] = 0;
   out_7014670293275445505[284] = 0;
   out_7014670293275445505[285] = 1;
   out_7014670293275445505[286] = 0;
   out_7014670293275445505[287] = 0;
   out_7014670293275445505[288] = 0;
   out_7014670293275445505[289] = 0;
   out_7014670293275445505[290] = 0;
   out_7014670293275445505[291] = 0;
   out_7014670293275445505[292] = 0;
   out_7014670293275445505[293] = 0;
   out_7014670293275445505[294] = 0;
   out_7014670293275445505[295] = 0;
   out_7014670293275445505[296] = 0;
   out_7014670293275445505[297] = 0;
   out_7014670293275445505[298] = 0;
   out_7014670293275445505[299] = 0;
   out_7014670293275445505[300] = 0;
   out_7014670293275445505[301] = 0;
   out_7014670293275445505[302] = 0;
   out_7014670293275445505[303] = 0;
   out_7014670293275445505[304] = 1;
   out_7014670293275445505[305] = 0;
   out_7014670293275445505[306] = 0;
   out_7014670293275445505[307] = 0;
   out_7014670293275445505[308] = 0;
   out_7014670293275445505[309] = 0;
   out_7014670293275445505[310] = 0;
   out_7014670293275445505[311] = 0;
   out_7014670293275445505[312] = 0;
   out_7014670293275445505[313] = 0;
   out_7014670293275445505[314] = 0;
   out_7014670293275445505[315] = 0;
   out_7014670293275445505[316] = 0;
   out_7014670293275445505[317] = 0;
   out_7014670293275445505[318] = 0;
   out_7014670293275445505[319] = 0;
   out_7014670293275445505[320] = 0;
   out_7014670293275445505[321] = 0;
   out_7014670293275445505[322] = 0;
   out_7014670293275445505[323] = 1;
}
void h_4(double *state, double *unused, double *out_6313034864693947496) {
   out_6313034864693947496[0] = state[6] + state[9];
   out_6313034864693947496[1] = state[7] + state[10];
   out_6313034864693947496[2] = state[8] + state[11];
}
void H_4(double *state, double *unused, double *out_7196709437315198547) {
   out_7196709437315198547[0] = 0;
   out_7196709437315198547[1] = 0;
   out_7196709437315198547[2] = 0;
   out_7196709437315198547[3] = 0;
   out_7196709437315198547[4] = 0;
   out_7196709437315198547[5] = 0;
   out_7196709437315198547[6] = 1;
   out_7196709437315198547[7] = 0;
   out_7196709437315198547[8] = 0;
   out_7196709437315198547[9] = 1;
   out_7196709437315198547[10] = 0;
   out_7196709437315198547[11] = 0;
   out_7196709437315198547[12] = 0;
   out_7196709437315198547[13] = 0;
   out_7196709437315198547[14] = 0;
   out_7196709437315198547[15] = 0;
   out_7196709437315198547[16] = 0;
   out_7196709437315198547[17] = 0;
   out_7196709437315198547[18] = 0;
   out_7196709437315198547[19] = 0;
   out_7196709437315198547[20] = 0;
   out_7196709437315198547[21] = 0;
   out_7196709437315198547[22] = 0;
   out_7196709437315198547[23] = 0;
   out_7196709437315198547[24] = 0;
   out_7196709437315198547[25] = 1;
   out_7196709437315198547[26] = 0;
   out_7196709437315198547[27] = 0;
   out_7196709437315198547[28] = 1;
   out_7196709437315198547[29] = 0;
   out_7196709437315198547[30] = 0;
   out_7196709437315198547[31] = 0;
   out_7196709437315198547[32] = 0;
   out_7196709437315198547[33] = 0;
   out_7196709437315198547[34] = 0;
   out_7196709437315198547[35] = 0;
   out_7196709437315198547[36] = 0;
   out_7196709437315198547[37] = 0;
   out_7196709437315198547[38] = 0;
   out_7196709437315198547[39] = 0;
   out_7196709437315198547[40] = 0;
   out_7196709437315198547[41] = 0;
   out_7196709437315198547[42] = 0;
   out_7196709437315198547[43] = 0;
   out_7196709437315198547[44] = 1;
   out_7196709437315198547[45] = 0;
   out_7196709437315198547[46] = 0;
   out_7196709437315198547[47] = 1;
   out_7196709437315198547[48] = 0;
   out_7196709437315198547[49] = 0;
   out_7196709437315198547[50] = 0;
   out_7196709437315198547[51] = 0;
   out_7196709437315198547[52] = 0;
   out_7196709437315198547[53] = 0;
}
void h_10(double *state, double *unused, double *out_7961301048127550649) {
   out_7961301048127550649[0] = 9.8100000000000005*sin(state[1]) - state[4]*state[8] + state[5]*state[7] + state[12] + state[15];
   out_7961301048127550649[1] = -9.8100000000000005*sin(state[0])*cos(state[1]) + state[3]*state[8] - state[5]*state[6] + state[13] + state[16];
   out_7961301048127550649[2] = -9.8100000000000005*cos(state[0])*cos(state[1]) - state[3]*state[7] + state[4]*state[6] + state[14] + state[17];
}
void H_10(double *state, double *unused, double *out_711629252157598912) {
   out_711629252157598912[0] = 0;
   out_711629252157598912[1] = 9.8100000000000005*cos(state[1]);
   out_711629252157598912[2] = 0;
   out_711629252157598912[3] = 0;
   out_711629252157598912[4] = -state[8];
   out_711629252157598912[5] = state[7];
   out_711629252157598912[6] = 0;
   out_711629252157598912[7] = state[5];
   out_711629252157598912[8] = -state[4];
   out_711629252157598912[9] = 0;
   out_711629252157598912[10] = 0;
   out_711629252157598912[11] = 0;
   out_711629252157598912[12] = 1;
   out_711629252157598912[13] = 0;
   out_711629252157598912[14] = 0;
   out_711629252157598912[15] = 1;
   out_711629252157598912[16] = 0;
   out_711629252157598912[17] = 0;
   out_711629252157598912[18] = -9.8100000000000005*cos(state[0])*cos(state[1]);
   out_711629252157598912[19] = 9.8100000000000005*sin(state[0])*sin(state[1]);
   out_711629252157598912[20] = 0;
   out_711629252157598912[21] = state[8];
   out_711629252157598912[22] = 0;
   out_711629252157598912[23] = -state[6];
   out_711629252157598912[24] = -state[5];
   out_711629252157598912[25] = 0;
   out_711629252157598912[26] = state[3];
   out_711629252157598912[27] = 0;
   out_711629252157598912[28] = 0;
   out_711629252157598912[29] = 0;
   out_711629252157598912[30] = 0;
   out_711629252157598912[31] = 1;
   out_711629252157598912[32] = 0;
   out_711629252157598912[33] = 0;
   out_711629252157598912[34] = 1;
   out_711629252157598912[35] = 0;
   out_711629252157598912[36] = 9.8100000000000005*sin(state[0])*cos(state[1]);
   out_711629252157598912[37] = 9.8100000000000005*sin(state[1])*cos(state[0]);
   out_711629252157598912[38] = 0;
   out_711629252157598912[39] = -state[7];
   out_711629252157598912[40] = state[6];
   out_711629252157598912[41] = 0;
   out_711629252157598912[42] = state[4];
   out_711629252157598912[43] = -state[3];
   out_711629252157598912[44] = 0;
   out_711629252157598912[45] = 0;
   out_711629252157598912[46] = 0;
   out_711629252157598912[47] = 0;
   out_711629252157598912[48] = 0;
   out_711629252157598912[49] = 0;
   out_711629252157598912[50] = 1;
   out_711629252157598912[51] = 0;
   out_711629252157598912[52] = 0;
   out_711629252157598912[53] = 1;
}
void h_13(double *state, double *unused, double *out_299714913723951974) {
   out_299714913723951974[0] = state[3];
   out_299714913723951974[1] = state[4];
   out_299714913723951974[2] = state[5];
}
void H_13(double *state, double *unused, double *out_8037760811062020268) {
   out_8037760811062020268[0] = 0;
   out_8037760811062020268[1] = 0;
   out_8037760811062020268[2] = 0;
   out_8037760811062020268[3] = 1;
   out_8037760811062020268[4] = 0;
   out_8037760811062020268[5] = 0;
   out_8037760811062020268[6] = 0;
   out_8037760811062020268[7] = 0;
   out_8037760811062020268[8] = 0;
   out_8037760811062020268[9] = 0;
   out_8037760811062020268[10] = 0;
   out_8037760811062020268[11] = 0;
   out_8037760811062020268[12] = 0;
   out_8037760811062020268[13] = 0;
   out_8037760811062020268[14] = 0;
   out_8037760811062020268[15] = 0;
   out_8037760811062020268[16] = 0;
   out_8037760811062020268[17] = 0;
   out_8037760811062020268[18] = 0;
   out_8037760811062020268[19] = 0;
   out_8037760811062020268[20] = 0;
   out_8037760811062020268[21] = 0;
   out_8037760811062020268[22] = 1;
   out_8037760811062020268[23] = 0;
   out_8037760811062020268[24] = 0;
   out_8037760811062020268[25] = 0;
   out_8037760811062020268[26] = 0;
   out_8037760811062020268[27] = 0;
   out_8037760811062020268[28] = 0;
   out_8037760811062020268[29] = 0;
   out_8037760811062020268[30] = 0;
   out_8037760811062020268[31] = 0;
   out_8037760811062020268[32] = 0;
   out_8037760811062020268[33] = 0;
   out_8037760811062020268[34] = 0;
   out_8037760811062020268[35] = 0;
   out_8037760811062020268[36] = 0;
   out_8037760811062020268[37] = 0;
   out_8037760811062020268[38] = 0;
   out_8037760811062020268[39] = 0;
   out_8037760811062020268[40] = 0;
   out_8037760811062020268[41] = 1;
   out_8037760811062020268[42] = 0;
   out_8037760811062020268[43] = 0;
   out_8037760811062020268[44] = 0;
   out_8037760811062020268[45] = 0;
   out_8037760811062020268[46] = 0;
   out_8037760811062020268[47] = 0;
   out_8037760811062020268[48] = 0;
   out_8037760811062020268[49] = 0;
   out_8037760811062020268[50] = 0;
   out_8037760811062020268[51] = 0;
   out_8037760811062020268[52] = 0;
   out_8037760811062020268[53] = 0;
}
void h_14(double *state, double *unused, double *out_5188196293456747057) {
   out_5188196293456747057[0] = state[6];
   out_5188196293456747057[1] = state[7];
   out_5188196293456747057[2] = state[8];
}
void H_14(double *state, double *unused, double *out_4113921005019826251) {
   out_4113921005019826251[0] = 0;
   out_4113921005019826251[1] = 0;
   out_4113921005019826251[2] = 0;
   out_4113921005019826251[3] = 0;
   out_4113921005019826251[4] = 0;
   out_4113921005019826251[5] = 0;
   out_4113921005019826251[6] = 1;
   out_4113921005019826251[7] = 0;
   out_4113921005019826251[8] = 0;
   out_4113921005019826251[9] = 0;
   out_4113921005019826251[10] = 0;
   out_4113921005019826251[11] = 0;
   out_4113921005019826251[12] = 0;
   out_4113921005019826251[13] = 0;
   out_4113921005019826251[14] = 0;
   out_4113921005019826251[15] = 0;
   out_4113921005019826251[16] = 0;
   out_4113921005019826251[17] = 0;
   out_4113921005019826251[18] = 0;
   out_4113921005019826251[19] = 0;
   out_4113921005019826251[20] = 0;
   out_4113921005019826251[21] = 0;
   out_4113921005019826251[22] = 0;
   out_4113921005019826251[23] = 0;
   out_4113921005019826251[24] = 0;
   out_4113921005019826251[25] = 1;
   out_4113921005019826251[26] = 0;
   out_4113921005019826251[27] = 0;
   out_4113921005019826251[28] = 0;
   out_4113921005019826251[29] = 0;
   out_4113921005019826251[30] = 0;
   out_4113921005019826251[31] = 0;
   out_4113921005019826251[32] = 0;
   out_4113921005019826251[33] = 0;
   out_4113921005019826251[34] = 0;
   out_4113921005019826251[35] = 0;
   out_4113921005019826251[36] = 0;
   out_4113921005019826251[37] = 0;
   out_4113921005019826251[38] = 0;
   out_4113921005019826251[39] = 0;
   out_4113921005019826251[40] = 0;
   out_4113921005019826251[41] = 0;
   out_4113921005019826251[42] = 0;
   out_4113921005019826251[43] = 0;
   out_4113921005019826251[44] = 1;
   out_4113921005019826251[45] = 0;
   out_4113921005019826251[46] = 0;
   out_4113921005019826251[47] = 0;
   out_4113921005019826251[48] = 0;
   out_4113921005019826251[49] = 0;
   out_4113921005019826251[50] = 0;
   out_4113921005019826251[51] = 0;
   out_4113921005019826251[52] = 0;
   out_4113921005019826251[53] = 0;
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
void pose_err_fun(double *nom_x, double *delta_x, double *out_997014461950394097) {
  err_fun(nom_x, delta_x, out_997014461950394097);
}
void pose_inv_err_fun(double *nom_x, double *true_x, double *out_6353800123876029529) {
  inv_err_fun(nom_x, true_x, out_6353800123876029529);
}
void pose_H_mod_fun(double *state, double *out_3424902227471290975) {
  H_mod_fun(state, out_3424902227471290975);
}
void pose_f_fun(double *state, double dt, double *out_6127419031156869083) {
  f_fun(state,  dt, out_6127419031156869083);
}
void pose_F_fun(double *state, double dt, double *out_7014670293275445505) {
  F_fun(state,  dt, out_7014670293275445505);
}
void pose_h_4(double *state, double *unused, double *out_6313034864693947496) {
  h_4(state, unused, out_6313034864693947496);
}
void pose_H_4(double *state, double *unused, double *out_7196709437315198547) {
  H_4(state, unused, out_7196709437315198547);
}
void pose_h_10(double *state, double *unused, double *out_7961301048127550649) {
  h_10(state, unused, out_7961301048127550649);
}
void pose_H_10(double *state, double *unused, double *out_711629252157598912) {
  H_10(state, unused, out_711629252157598912);
}
void pose_h_13(double *state, double *unused, double *out_299714913723951974) {
  h_13(state, unused, out_299714913723951974);
}
void pose_H_13(double *state, double *unused, double *out_8037760811062020268) {
  H_13(state, unused, out_8037760811062020268);
}
void pose_h_14(double *state, double *unused, double *out_5188196293456747057) {
  h_14(state, unused, out_5188196293456747057);
}
void pose_H_14(double *state, double *unused, double *out_4113921005019826251) {
  H_14(state, unused, out_4113921005019826251);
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
