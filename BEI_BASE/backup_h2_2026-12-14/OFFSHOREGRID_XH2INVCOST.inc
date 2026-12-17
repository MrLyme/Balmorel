* PARAMETER XH2INVCOST additions from the offshore grid add-on.
* Investment cost in new H2 pipeline capacity to and from offshore hubs (Money/MW).
*
* Read through base/addons/_hooks/xh2invcostadditions.inc, which base/addons/hydrogen/bb4/hydrogen_pardefine.inc
* includes right after HYDROGEN_XH2INVCOST.inc. The hook only includes this file when OFFSHOREGRID=yes,
* so runs with the hydrogen add-on but without the offshore grid add-on never see the hub names.
* This file sits in BEI_base/data, so only the BEI_base scenario reads it. base/data has no copy, so other
* scenarios are unchanged. To use it in another scenario, copy it into that scenario's data folder.
*
* Template: OFFSHOREGRID_XINVCOST.inc / OFFSHOREGRID_XLOSS.inc / OFFSHOREGRID_XCOST.inc.
* Every connection to or from an offshore hub that can get an electrical cable there can also get
* an H2 pipeline here: 410 connections (16 North Sea hubs and 18 Baltic Sea hubs), both directions.
* Connections between two onshore regions are NOT touched (they stay as in HYDROGEN_XH2INVCOST.inc).
*
* Pipeline length (km) = XLOSS in OFFSHOREGRID_XLOSS.inc / 0.00003 (that file uses 0.3 % loss per 100 km).
* These are the same distances as in the OFFSHOREGRID block of HYDROGEN_XH2LOSS.inc (0.22 % per 100 km).
*
* Why this file is needed: HYDROGEN_XH2INVCOST.inc only has hub pipelines for 2016 (old North Sea hubs),
* and its lines "XH2INVCOST(YYY,IRE,IRI)$(YYY.VAL ...)=XH2INVCOST('2030',IRE,IRI)" etc. then set every hub
* pipeline to 0 for 2017-2050. With XH2INVCOST = 0 the model cannot build any H2 pipeline to a hub, so H2
* made at a hub could not leave it and no electrolyser was ever built offshore.
* This file is read after HYDROGEN_XH2INVCOST.inc, so these assignments are not overwritten.
*
* ASSUMPTIONS (Kountouris et al. 2024, "A unified European hydrogen infrastructure planning to support the rapid
*              scale-up of hydrogen production", Nature Communications 15, 5517, doi:10.1038/s41467-024-49867-w):
* 1) Cost per km is the study's "offshore new" H2 pipeline cost (Supplementary Table 1, from the European Hydrogen Backbone
*    2022 report, where offshore = 1.7 x onshore pipelines of the same diameter):
*       902.13 EUR/MW/km in 2030, 676.45 in 2035 (linear interpolation), 450.77 from 2040 (kept constant to 2050).
*    The fall to 2040 is the study's switch from medium to large pipelines (economies of scale and learning), not a DEA projection.
*    The study's onshore pipelines in HYDROGEN_XH2INVCOST.inc (identical to the study's data) use the "onshore new" and
*    "repurposed" columns of the same table, e.g. 536.17 EUR/MW/km for new onshore pipelines in 2030.
* 2) All hub connections are new pipelines and are costed as fully offshore, including any onshore stretch to the onshore
*    region centre (the study weights mixed routes by their offshore/onshore length; we have no landfall data per link).
* 3) Money: the study's values are used as they are, exactly as the study implemented its own pipelines in Balmorel:
*    every value in HYDROGEN_XH2INVCOST.inc equals Supplementary Table 1 x length, with no conversion, so the table is read
*    as model money (EUR2012). Neither the study nor the EHB report states the table's price year. If it turns out to be
*    e.g. EUR2020, set OFFSHOREGRID_XH2MONEYCONV = 0.9334 (euro area HICP 2012/2020) - and convert the onshore pipelines too.
*    2030 cost = 902.13 Money/MW/km; 2040-2050 = 450.77 Money/MW/km.
* 4) Losses (0.22 % per 100 km in OFFSHOREGRID_XH2LOSS.inc) and the near-zero variable cost (OFFSHOREGRID_XH2COST.inc) are
*    the same as in the study, which accounts for compression energy through a lower electrolyser efficiency instead.
*    The study's 4 % discount rate and 50-year lifetime are the model's ANNUITYCXH2 and LIFETIME_XH2.
* 5) No fixed cost per connection (unlike the electrical cables, there is no converter station).
* 6) The 8 North Sea hubs that OFFSHOREGRID_XINVCOST.inc and HYDROGEN_XH2INVCOST.inc switch off
*    ("Reducing number of options") get no H2 pipelines either. See the block at the end of the distance list.
* Previous version (DEA 400 EUR2015/MW/km x 0.98 x 1.5 offshore factor = 588 EUR2012/MW/km in 2030): backup file
* OFFSHOREGRID_XH2INVCOST_DEA_588.inc in the project files.

SCALAR OFFSHOREGRID_XH2INVKM_2030 'Offshore new H2 pipeline cost, years up to 2034, Kountouris et al. 2024 Supp. Table 1 (EUR/MW/km)' /902.13/;
SCALAR OFFSHOREGRID_XH2INVKM_2035 'Offshore new H2 pipeline cost, years 2035-2039, Kountouris et al. 2024 Supp. Table 1 (EUR/MW/km)' /676.45/;
SCALAR OFFSHOREGRID_XH2INVKM_2040 'Offshore new H2 pipeline cost, years 2040-2050, Kountouris et al. 2024 Supp. Table 1 (EUR/MW/km)' /450.77/;
SCALAR OFFSHOREGRID_XH2MONEYCONV  'Money year conversion (1 = study values as implemented in the study; 0.9334 = EUR2020 -> EUR2012)' /1/;

PARAMETER OFFSHOREGRID_XH2DIST(IRRRE,IRRRI) 'Length of possible H2 pipelines to/from offshore hubs (km), one line per connection'
/
* --- North Sea hubs ---
'31_DE_OFF_2_Hub_BorWin'.'93_UK_OFF_2_Hub_DoggerBank_e'           250.38
'31_DE_OFF_2_Hub_BorWin'.'93_UK_OFF_2_Hub_DoggerBank_w'           299.18
'31_DE_OFF_2_Hub_BorWin'.'31_DE_OFF_2_Hub_DolWin'                  45.41
'31_DE_OFF_2_Hub_BorWin'.'31_DE_OFF_2_Hub_HelWin'                  91.72
'31_DE_OFF_2_Hub_BorWin'.'93_UK_OFF_2_Hub_HornSea_e'              272.26
'31_DE_OFF_2_Hub_BorWin'.'93_UK_OFF_2_Hub_HornSea_w'              319.75
'31_DE_OFF_2_Hub_BorWin'.'NSY_OFF_2_Hub_NO_c'                     278.09
'31_DE_OFF_2_Hub_BorWin'.'NSY_OFF_2_Hub_NO_e'                     289.64
'31_DE_OFF_2_Hub_BorWin'.'NSY_OFF_2_Hub_NO_w'                     284.14
'31_DE_OFF_2_Hub_BorWin'.'31_DE_OFF_2_Hub_NorWin'                  89.48
'31_DE_OFF_2_Hub_BorWin'.'31_DE_OFF_2_Hub_SylWin'                  98.23
'31_DE_OFF_2_Hub_BorWin'.'NL3_OFF_2_Hub_UKandNL_e'                236.22
'31_DE_OFF_2_Hub_BorWin'.'90_UK_OFF_2_Hub_UKandNL_w'              287.48
'31_DE_OFF_2_Hub_BorWin'.'31_DE_OFF_2_Hub_WeiWin'                  42.10
'31_DE_OFF_2_Hub_BorWin'.'DK_w_OFF_2_Hub_DK_hub'                  161.79
'31_DE_OFF_2_Hub_BorWin'.'DE4-W'                                  231.62
'31_DE_OFF_2_Hub_BorWin'.'DK1'                                    268.09
'31_DE_OFF_2_Hub_BorWin'.'NL'                                     242.67
'31_DE_OFF_2_Hub_BorWin'.'NO2'                                    490.22
'31_DE_OFF_2_Hub_BorWin'.'UK'                                     465.98
'93_UK_OFF_2_Hub_DoggerBank_e'.'93_UK_OFF_2_Hub_DoggerBank_w'      67.54
'93_UK_OFF_2_Hub_DoggerBank_e'.'31_DE_OFF_2_Hub_DolWin'           287.90
'93_UK_OFF_2_Hub_DoggerBank_e'.'31_DE_OFF_2_Hub_HelWin'           331.52
'93_UK_OFF_2_Hub_DoggerBank_e'.'93_UK_OFF_2_Hub_HornSea_e'        155.47
'93_UK_OFF_2_Hub_DoggerBank_e'.'93_UK_OFF_2_Hub_HornSea_w'        162.13
'93_UK_OFF_2_Hub_DoggerBank_e'.'NSY_OFF_2_Hub_NO_c'               222.80
'93_UK_OFF_2_Hub_DoggerBank_e'.'NSY_OFF_2_Hub_NO_e'               277.10
'93_UK_OFF_2_Hub_DoggerBank_e'.'NSY_OFF_2_Hub_NO_w'               146.42
'93_UK_OFF_2_Hub_DoggerBank_e'.'31_DE_OFF_2_Hub_NorWin'           168.80
'93_UK_OFF_2_Hub_DoggerBank_e'.'31_DE_OFF_2_Hub_SylWin'           286.29
'93_UK_OFF_2_Hub_DoggerBank_e'.'NL3_OFF_2_Hub_UKandNL_e'          263.92
'93_UK_OFF_2_Hub_DoggerBank_e'.'90_UK_OFF_2_Hub_UKandNL_w'        263.82
'93_UK_OFF_2_Hub_DoggerBank_e'.'31_DE_OFF_2_Hub_WeiWin'           230.11
'93_UK_OFF_2_Hub_DoggerBank_e'.'DK_w_OFF_2_Hub_DK_hub'            299.12
'93_UK_OFF_2_Hub_DoggerBank_e'.'BE'                               509.37
'93_UK_OFF_2_Hub_DoggerBank_e'.'DE4-W'                            480.89
'93_UK_OFF_2_Hub_DoggerBank_e'.'DK1'                              418.54
'93_UK_OFF_2_Hub_DoggerBank_e'.'NL'                               383.65
'93_UK_OFF_2_Hub_DoggerBank_e'.'NO2'                              480.76
'93_UK_OFF_2_Hub_DoggerBank_e'.'UK'                               286.97
'93_UK_OFF_2_Hub_DoggerBank_w'.'31_DE_OFF_2_Hub_DolWin'           331.87
'93_UK_OFF_2_Hub_DoggerBank_w'.'31_DE_OFF_2_Hub_HelWin'           385.49
'93_UK_OFF_2_Hub_DoggerBank_w'.'93_UK_OFF_2_Hub_HornSea_e'        124.06
'93_UK_OFF_2_Hub_DoggerBank_w'.'93_UK_OFF_2_Hub_HornSea_w'        110.57
'93_UK_OFF_2_Hub_DoggerBank_w'.'NSY_OFF_2_Hub_NO_c'               286.22
'93_UK_OFF_2_Hub_DoggerBank_w'.'NSY_OFF_2_Hub_NO_e'               342.10
'93_UK_OFF_2_Hub_DoggerBank_w'.'NSY_OFF_2_Hub_NO_w'               203.65
'93_UK_OFF_2_Hub_DoggerBank_w'.'31_DE_OFF_2_Hub_NorWin'           225.56
'93_UK_OFF_2_Hub_DoggerBank_w'.'31_DE_OFF_2_Hub_SylWin'           346.83
'93_UK_OFF_2_Hub_DoggerBank_w'.'NL3_OFF_2_Hub_UKandNL_e'          256.74
'93_UK_OFF_2_Hub_DoggerBank_w'.'90_UK_OFF_2_Hub_UKandNL_w'        241.05
'93_UK_OFF_2_Hub_DoggerBank_w'.'31_DE_OFF_2_Hub_WeiWin'           285.16
'93_UK_OFF_2_Hub_DoggerBank_w'.'DK_w_OFF_2_Hub_DK_hub'            364.50
'93_UK_OFF_2_Hub_DoggerBank_w'.'BE'                               499.02
'93_UK_OFF_2_Hub_DoggerBank_w'.'DE4-W'                            524.68
'93_UK_OFF_2_Hub_DoggerBank_w'.'DK1'                              484.97
'93_UK_OFF_2_Hub_DoggerBank_w'.'NL'                               392.95
'93_UK_OFF_2_Hub_DoggerBank_w'.'NO2'                              541.15
'93_UK_OFF_2_Hub_DoggerBank_w'.'UK'                               224.43
'31_DE_OFF_2_Hub_DolWin'.'31_DE_OFF_2_Hub_HelWin'                  86.89
'31_DE_OFF_2_Hub_DolWin'.'93_UK_OFF_2_Hub_HornSea_e'              289.96
'31_DE_OFF_2_Hub_DolWin'.'93_UK_OFF_2_Hub_HornSea_w'              339.99
'31_DE_OFF_2_Hub_DolWin'.'NSY_OFF_2_Hub_NO_c'                     322.58
'31_DE_OFF_2_Hub_DolWin'.'NSY_OFF_2_Hub_NO_e'                     331.60
'31_DE_OFF_2_Hub_DolWin'.'NSY_OFF_2_Hub_NO_w'                     329.33
'31_DE_OFF_2_Hub_DolWin'.'31_DE_OFF_2_Hub_NorWin'                 133.49
'31_DE_OFF_2_Hub_DolWin'.'31_DE_OFF_2_Hub_SylWin'                 124.88
'31_DE_OFF_2_Hub_DolWin'.'NL3_OFF_2_Hub_UKandNL_e'                230.51
'31_DE_OFF_2_Hub_DolWin'.'90_UK_OFF_2_Hub_UKandNL_w'              286.81
'31_DE_OFF_2_Hub_DolWin'.'31_DE_OFF_2_Hub_WeiWin'                  86.21
'31_DE_OFF_2_Hub_DolWin'.'DK_w_OFF_2_Hub_DK_hub'                  192.38
'31_DE_OFF_2_Hub_DolWin'.'DE4-W'                                  193.32
'31_DE_OFF_2_Hub_DolWin'.'DK1'                                    286.44
'31_DE_OFF_2_Hub_DolWin'.'NL'                                     210.35
'31_DE_OFF_2_Hub_DolWin'.'NO2'                                    527.67
'31_DE_OFF_2_Hub_DolWin'.'UK'                                     474.89
'31_DE_OFF_2_Hub_HelWin'.'93_UK_OFF_2_Hub_HornSea_e'              363.94
'31_DE_OFF_2_Hub_HelWin'.'93_UK_OFF_2_Hub_HornSea_w'              411.42
'31_DE_OFF_2_Hub_HelWin'.'NSY_OFF_2_Hub_NO_c'                     304.86
'31_DE_OFF_2_Hub_HelWin'.'NSY_OFF_2_Hub_NO_e'                     298.27
'31_DE_OFF_2_Hub_HelWin'.'NSY_OFF_2_Hub_NO_w'                     335.46
'31_DE_OFF_2_Hub_HelWin'.'31_DE_OFF_2_Hub_NorWin'                 162.88
'31_DE_OFF_2_Hub_HelWin'.'31_DE_OFF_2_Hub_SylWin'                  75.01
'31_DE_OFF_2_Hub_HelWin'.'NL3_OFF_2_Hub_UKandNL_e'                316.92
'31_DE_OFF_2_Hub_HelWin'.'90_UK_OFF_2_Hub_UKandNL_w'              372.14
'31_DE_OFF_2_Hub_HelWin'.'31_DE_OFF_2_Hub_WeiWin'                 101.42
'31_DE_OFF_2_Hub_HelWin'.'DK_w_OFF_2_Hub_DK_hub'                  136.07
'31_DE_OFF_2_Hub_HelWin'.'DE4-W'                                  171.93
'31_DE_OFF_2_Hub_HelWin'.'DK1'                                    206.45
'31_DE_OFF_2_Hub_HelWin'.'NL'                                     287.48
'31_DE_OFF_2_Hub_HelWin'.'NO2'                                    474.24
'31_DE_OFF_2_Hub_HelWin'.'UK'                                     556.04
'93_UK_OFF_2_Hub_HornSea_e'.'93_UK_OFF_2_Hub_HornSea_w'            52.33
'93_UK_OFF_2_Hub_HornSea_e'.'NSY_OFF_2_Hub_NO_c'                  367.64
'93_UK_OFF_2_Hub_HornSea_e'.'NSY_OFF_2_Hub_NO_e'                  416.18
'93_UK_OFF_2_Hub_HornSea_e'.'NSY_OFF_2_Hub_NO_w'                  300.22
'93_UK_OFF_2_Hub_HornSea_e'.'31_DE_OFF_2_Hub_NorWin'              231.18
'93_UK_OFF_2_Hub_HornSea_e'.'31_DE_OFF_2_Hub_SylWin'              349.25
'93_UK_OFF_2_Hub_HornSea_e'.'NL3_OFF_2_Hub_UKandNL_e'             141.59
'93_UK_OFF_2_Hub_HornSea_e'.'90_UK_OFF_2_Hub_UKandNL_w'           117.19
'93_UK_OFF_2_Hub_HornSea_e'.'31_DE_OFF_2_Hub_WeiWin'              276.37
'93_UK_OFF_2_Hub_HornSea_e'.'DK_w_OFF_2_Hub_DK_hub'               387.93
'93_UK_OFF_2_Hub_HornSea_e'.'BE'                                  377.24
'93_UK_OFF_2_Hub_HornSea_e'.'DE4-W'                               470.54
'93_UK_OFF_2_Hub_HornSea_e'.'DK1'                                 510.78
'93_UK_OFF_2_Hub_HornSea_e'.'NL'                                  288.50
'93_UK_OFF_2_Hub_HornSea_e'.'NO2'                                 627.44
'93_UK_OFF_2_Hub_HornSea_e'.'UK'                                  203.43
'93_UK_OFF_2_Hub_HornSea_w'.'NSY_OFF_2_Hub_NO_c'                  383.81
'93_UK_OFF_2_Hub_HornSea_w'.'NSY_OFF_2_Hub_NO_e'                  436.11
'93_UK_OFF_2_Hub_HornSea_w'.'NSY_OFF_2_Hub_NO_w'                  308.01
'93_UK_OFF_2_Hub_HornSea_w'.'31_DE_OFF_2_Hub_NorWin'              270.56
'93_UK_OFF_2_Hub_HornSea_w'.'31_DE_OFF_2_Hub_SylWin'              391.61
'93_UK_OFF_2_Hub_HornSea_w'.'NL3_OFF_2_Hub_UKandNL_e'             187.62
'93_UK_OFF_2_Hub_HornSea_w'.'90_UK_OFF_2_Hub_UKandNL_w'           151.40
'93_UK_OFF_2_Hub_HornSea_w'.'31_DE_OFF_2_Hub_WeiWin'              320.27
'93_UK_OFF_2_Hub_HornSea_w'.'DK_w_OFF_2_Hub_DK_hub'               425.28
'93_UK_OFF_2_Hub_HornSea_w'.'BE'                                  412.66
'93_UK_OFF_2_Hub_HornSea_w'.'DE4-W'                               522.43
'93_UK_OFF_2_Hub_HornSea_w'.'DK1'                                 548.45
'93_UK_OFF_2_Hub_HornSea_w'.'NL'                                  336.94
'93_UK_OFF_2_Hub_HornSea_w'.'NO2'                                 642.68
'93_UK_OFF_2_Hub_HornSea_w'.'UK'                                  174.86
'NSY_OFF_2_Hub_NO_c'.'NSY_OFF_2_Hub_NO_e'                          59.02
'NSY_OFF_2_Hub_NO_c'.'NSY_OFF_2_Hub_NO_w'                          90.80
'NSY_OFF_2_Hub_NO_c'.'31_DE_OFF_2_Hub_NorWin'                     205.43
'NSY_OFF_2_Hub_NO_c'.'31_DE_OFF_2_Hub_SylWin'                     230.56
'NSY_OFF_2_Hub_NO_c'.'NL3_OFF_2_Hub_UKandNL_e'                    434.72
'NSY_OFF_2_Hub_NO_c'.'90_UK_OFF_2_Hub_UKandNL_w'                  457.00
'NSY_OFF_2_Hub_NO_c'.'31_DE_OFF_2_Hub_WeiWin'                     236.40
'NSY_OFF_2_Hub_NO_c'.'DK_w_OFF_2_Hub_DK_hub'                      188.38
'NSY_OFF_2_Hub_NO_c'.'DE4-W'                                      476.47
'NSY_OFF_2_Hub_NO_c'.'DK1'                                        265.23
'NSY_OFF_2_Hub_NO_c'.'NL'                                         505.05
'NSY_OFF_2_Hub_NO_c'.'NO2'                                        259.84
'NSY_OFF_2_Hub_NO_c'.'UK'                                         475.87
'NSY_OFF_2_Hub_NO_e'.'NSY_OFF_2_Hub_NO_w'                         149.82
'NSY_OFF_2_Hub_NO_e'.'31_DE_OFF_2_Hub_NorWin'                     230.53
'NSY_OFF_2_Hub_NO_e'.'31_DE_OFF_2_Hub_SylWin'                     223.55
'NSY_OFF_2_Hub_NO_e'.'NL3_OFF_2_Hub_UKandNL_e'                    470.94
'NSY_OFF_2_Hub_NO_e'.'90_UK_OFF_2_Hub_UKandNL_w'                  498.56
'NSY_OFF_2_Hub_NO_e'.'31_DE_OFF_2_Hub_WeiWin'                     247.68
'NSY_OFF_2_Hub_NO_e'.'DK_w_OFF_2_Hub_DK_hub'                      168.06
'NSY_OFF_2_Hub_NO_e'.'DE4-W'                                      466.19
'NSY_OFF_2_Hub_NO_e'.'DK1'                                        220.44
'NSY_OFF_2_Hub_NO_e'.'NL'                                         526.80
'NSY_OFF_2_Hub_NO_e'.'NO2'                                        214.89
'NSY_OFF_2_Hub_NO_e'.'UK'                                         534.86
'NSY_OFF_2_Hub_NO_w'.'31_DE_OFF_2_Hub_NorWin'                     197.20
'NSY_OFF_2_Hub_NO_w'.'31_DE_OFF_2_Hub_SylWin'                     267.52
'NSY_OFF_2_Hub_NO_w'.'NL3_OFF_2_Hub_UKandNL_e'                    389.84
'NSY_OFF_2_Hub_NO_w'.'90_UK_OFF_2_Hub_UKandNL_w'                  401.53
'NSY_OFF_2_Hub_NO_w'.'31_DE_OFF_2_Hub_WeiWin'                     246.96
'NSY_OFF_2_Hub_NO_w'.'DK_w_OFF_2_Hub_DK_hub'                      245.29
'NSY_OFF_2_Hub_NO_w'.'DE4-W'                                      505.30
'NSY_OFF_2_Hub_NO_w'.'DK1'                                        342.57
'NSY_OFF_2_Hub_NO_w'.'NL'                                         483.69
'NSY_OFF_2_Hub_NO_w'.'NO2'                                        337.64
'NSY_OFF_2_Hub_NO_w'.'UK'                                         385.12
'31_DE_OFF_2_Hub_NorWin'.'31_DE_OFF_2_Hub_SylWin'                 122.90
'31_DE_OFF_2_Hub_NorWin'.'NL3_OFF_2_Hub_UKandNL_e'                245.59
'31_DE_OFF_2_Hub_NorWin'.'90_UK_OFF_2_Hub_UKandNL_w'              282.61
'31_DE_OFF_2_Hub_NorWin'.'31_DE_OFF_2_Hub_WeiWin'                  61.51
'31_DE_OFF_2_Hub_NorWin'.'DK_w_OFF_2_Hub_DK_hub'                  157.04
'31_DE_OFF_2_Hub_NorWin'.'DE4-W'                                  319.71
'31_DE_OFF_2_Hub_NorWin'.'DK1'                                    279.63
'31_DE_OFF_2_Hub_NorWin'.'NL'                                     299.64
'31_DE_OFF_2_Hub_NorWin'.'NO2'                                    442.68
'31_DE_OFF_2_Hub_NorWin'.'UK'                                     434.16
'31_DE_OFF_2_Hub_SylWin'.'NL3_OFF_2_Hub_UKandNL_e'                332.64
'31_DE_OFF_2_Hub_SylWin'.'90_UK_OFF_2_Hub_UKandNL_w'              381.07
'31_DE_OFF_2_Hub_SylWin'.'31_DE_OFF_2_Hub_WeiWin'                  74.23
'31_DE_OFF_2_Hub_SylWin'.'DK_w_OFF_2_Hub_DK_hub'                   67.88
'31_DE_OFF_2_Hub_SylWin'.'DE4-W'                                  245.94
'31_DE_OFF_2_Hub_SylWin'.'DK1'                                    170.80
'31_DE_OFF_2_Hub_SylWin'.'NL'                                     335.06
'31_DE_OFF_2_Hub_SylWin'.'NO2'                                    406.39
'31_DE_OFF_2_Hub_SylWin'.'UK'                                     549.83
'NL3_OFF_2_Hub_UKandNL_e'.'90_UK_OFF_2_Hub_UKandNL_w'              61.19
'NL3_OFF_2_Hub_UKandNL_e'.'31_DE_OFF_2_Hub_WeiWin'                261.29
'NL3_OFF_2_Hub_UKandNL_e'.'DK_w_OFF_2_Hub_DK_hub'                 389.67
'NL3_OFF_2_Hub_UKandNL_e'.'BE'                                    245.51
'NL3_OFF_2_Hub_UKandNL_e'.'DK1'                                   503.44
'NL3_OFF_2_Hub_UKandNL_e'.'NL'                                    150.27
'NL3_OFF_2_Hub_UKandNL_e'.'NO2'                                   685.48
'NL3_OFF_2_Hub_UKandNL_e'.'UK'                                    260.48
'90_UK_OFF_2_Hub_UKandNL_w'.'31_DE_OFF_2_Hub_WeiWin'              307.76
'90_UK_OFF_2_Hub_UKandNL_w'.'DK_w_OFF_2_Hub_DK_hub'               433.95
'90_UK_OFF_2_Hub_UKandNL_w'.'BE'                                  261.71
'90_UK_OFF_2_Hub_UKandNL_w'.'DK1'                                 551.37
'90_UK_OFF_2_Hub_UKandNL_w'.'NL'                                  202.45
'90_UK_OFF_2_Hub_UKandNL_w'.'NO2'                                 713.31
'90_UK_OFF_2_Hub_UKandNL_w'.'UK'                                  199.45
'31_DE_OFF_2_Hub_WeiWin'.'DK_w_OFF_2_Hub_DK_hub'                  128.81
'31_DE_OFF_2_Hub_WeiWin'.'DE4-W'                                  261.11
'31_DE_OFF_2_Hub_WeiWin'.'DK1'                                    243.62
'31_DE_OFF_2_Hub_WeiWin'.'NL'                                     282.40
'31_DE_OFF_2_Hub_WeiWin'.'NO2'                                    449.92
'31_DE_OFF_2_Hub_WeiWin'.'UK'                                     475.96
'DK_w_OFF_2_Hub_DK_hub'.'DE4-W'                                   298.92
'DK_w_OFF_2_Hub_DK_hub'.'DK1'                                     123.17
'DK_w_OFF_2_Hub_DK_hub'.'NL'                                      402.11
'DK_w_OFF_2_Hub_DK_hub'.'NO2'                                     339.34
'DK_w_OFF_2_Hub_DK_hub'.'UK'                                      585.84
* --- Baltic Sea hubs ---
'DE_hub_1'.'DK_hub_1'                                              76.09
'DE_hub_1'.'DK_hub_2'                                              29.21
'DE_hub_1'.'DK_hub_3'                                             284.68
'DE_hub_1'.'EE_hub_2'                                             586.59
'DE_hub_1'.'LT_hub_1'                                             426.46
'DE_hub_1'.'LV_hub_1'                                             505.51
'DE_hub_1'.'PL_hub_1'                                             206.01
'DE_hub_1'.'SE_hub_3'                                             230.86
'DE_hub_1'.'DE4-E'                                                334.53
'DE_hub_1'.'DE4-N'                                                263.98
'DE_hub_1'.'DK2'                                                  148.15
'DE_hub_1'.'EE'                                                   829.89
'DE_hub_1'.'FIN'                                                 1227.55
'DE_hub_1'.'LT'                                                   645.09
'DE_hub_1'.'LV'                                                   680.20
'DE_hub_1'.'PL'                                                   503.15
'DE_hub_1'.'SE4'                                                  232.17
'DK_hub_1'.'DK_hub_2'                                              99.96
'DK_hub_1'.'DK_hub_3'                                             220.47
'DK_hub_1'.'EE_hub_2'                                             619.35
'DK_hub_1'.'LT_hub_1'                                             483.41
'DK_hub_1'.'LV_hub_1'                                             550.01
'DK_hub_1'.'PL_hub_1'                                             273.48
'DK_hub_1'.'SE_hub_3'                                             286.15
'DK_hub_1'.'DE4-E'                                                340.82
'DK_hub_1'.'DE4-N'                                                214.20
'DK_hub_1'.'DK2'                                                   72.23
'DK_hub_1'.'EE'                                                   867.72
'DK_hub_1'.'LT'                                                   709.36
'DK_hub_1'.'LV'                                                   731.47
'DK_hub_1'.'PL'                                                   577.10
'DK_hub_1'.'SE4'                                                  213.33
'DK_hub_2'.'DK_hub_3'                                             296.31
'DK_hub_2'.'EE_hub_2'                                             560.63
'DK_hub_2'.'LT_hub_1'                                             397.31
'DK_hub_2'.'LV_hub_1'                                             477.56
'DK_hub_2'.'PL_hub_1'                                             177.23
'DK_hub_2'.'SE_hub_3'                                             202.01
'DK_hub_2'.'DE4-E'                                                355.05
'DK_hub_2'.'DE4-N'                                                293.18
'DK_hub_2'.'DK2'                                                  170.42
'DK_hub_2'.'EE'                                                   802.73
'DK_hub_2'.'FIN'                                                 1205.99
'DK_hub_2'.'LT'                                                   616.10
'DK_hub_2'.'LV'                                                   651.34
'DK_hub_2'.'PL'                                                   487.31
'DK_hub_2'.'SE4'                                                  225.13
'DK_hub_3'.'DE4-N'                                                317.57
'DK_hub_3'.'DK1'                                                  120.19
'DK_hub_3'.'DK2'                                                  163.62
'DK_hub_3'.'NO1'                                                  438.04
'DK_hub_3'.'NO2'                                                  324.50
'DK_hub_3'.'SE3'                                                  354.46
'DK_hub_3'.'SE4'                                                  176.46
'EE_hub_1'.'EE_hub_2'                                             142.87
'EE_hub_1'.'FI_hub_1'                                             148.05
'EE_hub_1'.'FI_hub_2'                                             225.67
'EE_hub_1'.'LV_hub_2'                                             185.80
'EE_hub_1'.'PL_hub_1'                                             578.94
'EE_hub_1'.'SE_hub_1'                                             382.93
'EE_hub_1'.'SE_hub_2'                                             181.25
'EE_hub_1'.'SE_hub_3'                                             517.15
'EE_hub_1'.'SE_hub_4'                                             326.94
'EE_hub_1'.'DE4-E'                                               1049.70
'EE_hub_1'.'EE'                                                   150.09
'EE_hub_1'.'FIN'                                                  542.56
'EE_hub_1'.'LV'                                                   253.91
'EE_hub_1'.'SE2'                                                  614.42
'EE_hub_1'.'SE3'                                                  476.40
'EE_hub_1'.'SE4'                                                  579.14
'EE_hub_2'.'FI_hub_1'                                             172.69
'EE_hub_2'.'FI_hub_2'                                             284.14
'EE_hub_2'.'FI_hub_4'                                             565.44
'EE_hub_2'.'LT_hub_1'                                             255.48
'EE_hub_2'.'LV_hub_1'                                             125.99
'EE_hub_2'.'LV_hub_2'                                             151.57
'EE_hub_2'.'PL_hub_1'                                             436.16
'EE_hub_2'.'SE_hub_1'                                             438.55
'EE_hub_2'.'SE_hub_2'                                             177.82
'EE_hub_2'.'SE_hub_3'                                             374.37
'EE_hub_2'.'SE_hub_4'                                             232.43
'EE_hub_2'.'DE4-E'                                                907.55
'EE_hub_2'.'EE'                                                   251.92
'EE_hub_2'.'FIN'                                                  679.49
'EE_hub_2'.'LV'                                                   216.90
'EE_hub_2'.'PL'                                                   720.17
'EE_hub_2'.'SE2'                                                  656.51
'EE_hub_2'.'SE3'                                                  415.01
'EE_hub_2'.'SE4'                                                  456.33
'FI_hub_1'.'FI_hub_2'                                             112.12
'FI_hub_1'.'FI_hub_4'                                             397.17
'FI_hub_1'.'LT_hub_1'                                             415.98
'FI_hub_1'.'LV_hub_1'                                             292.56
'FI_hub_1'.'PL_hub_1'                                             558.19
'FI_hub_1'.'SE_hub_1'                                             266.29
'FI_hub_1'.'SE_hub_2'                                              39.52
'FI_hub_1'.'SE_hub_3'                                             489.41
'FI_hub_1'.'SE_hub_4'                                             221.33
'FI_hub_1'.'DE4-E'                                               1002.24
'FI_hub_1'.'EE'                                                   296.66
'FI_hub_1'.'FIN'                                                  558.81
'FI_hub_1'.'SE2'                                                  488.76
'FI_hub_1'.'SE3'                                                  336.86
'FI_hub_1'.'SE4'                                                  487.80
'FI_hub_2'.'FI_hub_4'                                             286.37
'FI_hub_2'.'LT_hub_1'                                             527.10
'FI_hub_2'.'LV_hub_1'                                             404.64
'FI_hub_2'.'PL_hub_1'                                             657.45
'FI_hub_2'.'SE_hub_1'                                             159.32
'FI_hub_2'.'SE_hub_2'                                             123.41
'FI_hub_2'.'SE_hub_4'                                             290.00
'FI_hub_2'.'DE4-E'                                               1085.12
'FI_hub_2'.'EE'                                                   357.15
'FI_hub_2'.'FIN'                                                  483.78
'FI_hub_2'.'PL'                                                   989.99
'FI_hub_2'.'SE2'                                                  389.10
'FI_hub_2'.'SE3'                                                  343.13
'FI_hub_3'.'FI_hub_4'                                             257.21
'FI_hub_3'.'SE_hub_1'                                             432.70
'FI_hub_3'.'FIN'                                                  229.57
'FI_hub_3'.'SE1'                                                  253.12
'FI_hub_3'.'SE2'                                                  450.77
'FI_hub_3'.'SE3'                                                  782.78
'FI_hub_4'.'LT_hub_1'                                             813.11
'FI_hub_4'.'LV_hub_1'                                             688.92
'FI_hub_4'.'SE_hub_1'                                             175.83
'FI_hub_4'.'SE_hub_2'                                             408.91
'FI_hub_4'.'FIN'                                                  333.68
'FI_hub_4'.'PL'                                                  1276.36
'FI_hub_4'.'SE1'                                                  376.65
'FI_hub_4'.'SE2'                                                  256.18
'FI_hub_4'.'SE3'                                                  525.75
'LT_hub_1'.'LV_hub_1'                                             130.22
'LT_hub_1'.'PL_hub_1'                                             230.02
'LT_hub_1'.'SE_hub_1'                                             670.34
'LT_hub_1'.'SE_hub_2'                                             407.03
'LT_hub_1'.'SE_hub_3'                                             197.30
'LT_hub_1'.'DE4-E'                                                707.70
'LT_hub_1'.'DE4-N'                                                690.31
'LT_hub_1'.'FIN'                                                  930.71
'LT_hub_1'.'LT'                                                   239.44
'LT_hub_1'.'LV'                                                   258.27
'LT_hub_1'.'PL'                                                   465.33
'LT_hub_1'.'SE3'                                                  524.40
'LT_hub_1'.'SE4'                                                  405.26
'LV_hub_1'.'PL_hub_1'                                             331.70
'LV_hub_1'.'SE_hub_1'                                             553.98
'LV_hub_1'.'SE_hub_2'                                             289.08
'LV_hub_1'.'SE_hub_3'                                             278.83
'LV_hub_1'.'SE_hub_4'                                             268.58
'LV_hub_1'.'DE4-E'                                                811.40
'LV_hub_1'.'DE4-N'                                                763.49
'LV_hub_1'.'EE'                                                   328.86
'LV_hub_1'.'FIN'                                                  800.99
'LV_hub_1'.'LV'                                                   191.47
'LV_hub_1'.'PL'                                                   594.21
'LV_hub_1'.'SE2'                                                  762.73
'LV_hub_1'.'SE3'                                                  463.13
'LV_hub_1'.'SE4'                                                  422.17
'LV_hub_2'.'EE'                                                   184.42
'LV_hub_2'.'LV'                                                    71.32
'PL_hub_1'.'SE_hub_2'                                             535.11
'PL_hub_1'.'SE_hub_3'                                              70.69
'PL_hub_1'.'SE_hub_4'                                             390.66
'PL_hub_1'.'DE4-E'                                                480.67
'PL_hub_1'.'DE4-N'                                                468.06
'PL_hub_1'.'DK2'                                                  338.40
'PL_hub_1'.'EE'                                                   660.27
'PL_hub_1'.'FIN'                                                 1109.46
'PL_hub_1'.'LT'                                                   439.26
'PL_hub_1'.'LV'                                                   488.20
'PL_hub_1'.'PL'                                                   391.66
'PL_hub_1'.'SE3'                                                  521.58
'PL_hub_1'.'SE4'                                                  286.90
'SE_hub_1'.'SE_hub_2'                                             264.92
'SE_hub_1'.'EE'                                                   504.59
'SE_hub_1'.'FIN'                                                  469.77
'SE_hub_1'.'PL'                                                  1126.53
'SE_hub_1'.'SE2'                                                  232.45
'SE_hub_1'.'SE3'                                                  352.07
'SE_hub_2'.'SE_hub_3'                                             465.44
'SE_hub_2'.'SE_hub_4'                                             184.66
'SE_hub_2'.'DE4-E'                                                971.60
'SE_hub_2'.'EE'                                                   331.15
'SE_hub_2'.'FIN'                                                  589.92
'SE_hub_2'.'PL'                                                   867.93
'SE_hub_2'.'SE2'                                                  478.73
'SE_hub_2'.'SE3'                                                  298.56
'SE_hub_2'.'SE4'                                                  451.31
'SE_hub_3'.'SE_hub_4'                                             320.34
'SE_hub_3'.'DE4-E'                                                534.50
'SE_hub_3'.'DE4-N'                                                493.92
'SE_hub_3'.'DK2'                                                  342.22
'SE_hub_3'.'EE'                                                   607.00
'SE_hub_3'.'FIN'                                                 1042.94
'SE_hub_3'.'LT'                                                   426.96
'SE_hub_3'.'LV'                                                   449.35
'SE_hub_3'.'PL'                                                   452.91
'SE_hub_3'.'SE3'                                                  457.73
'SE_hub_3'.'SE4'                                                  245.73
'SE_hub_4'.'EE'                                                   468.73
'SE_hub_4'.'FIN'                                                  771.07
'SE_hub_4'.'LT'                                                   538.71
'SE_hub_4'.'LV'                                                   437.36
'SE_hub_4'.'PL'                                                   760.55
'SE_hub_4'.'SE3'                                                  194.56
/;

* Same length in both directions
OFFSHOREGRID_XH2DIST(IRRRE,IRRRI)$(NOT OFFSHOREGRID_XH2DIST(IRRRE,IRRRI)) = OFFSHOREGRID_XH2DIST(IRRRI,IRRRE);

* Reducing number of options to a few (same 8 North Sea hubs as in OFFSHOREGRID_XINVCOST.inc and HYDROGEN_XH2INVCOST.inc).
* Comment out a pair of lines to allow H2 pipelines for that hub again.
OFFSHOREGRID_XH2DIST('31_DE_OFF_2_Hub_SylWin',IRRRI)=0;
OFFSHOREGRID_XH2DIST(IRRRE,'31_DE_OFF_2_Hub_SylWin')=0;
OFFSHOREGRID_XH2DIST('93_UK_OFF_2_Hub_DoggerBank_e',IRRRI)=0;
OFFSHOREGRID_XH2DIST(IRRRE,'93_UK_OFF_2_Hub_DoggerBank_e')=0;
OFFSHOREGRID_XH2DIST('31_DE_OFF_2_Hub_DolWin',IRRRI)=0;
OFFSHOREGRID_XH2DIST(IRRRE,'31_DE_OFF_2_Hub_DolWin')=0;
OFFSHOREGRID_XH2DIST('31_DE_OFF_2_Hub_WeiWin',IRRRI)=0;
OFFSHOREGRID_XH2DIST(IRRRE,'31_DE_OFF_2_Hub_WeiWin')=0;
OFFSHOREGRID_XH2DIST('93_UK_OFF_2_Hub_HornSea_e',IRRRI)=0;
OFFSHOREGRID_XH2DIST(IRRRE,'93_UK_OFF_2_Hub_HornSea_e')=0;
OFFSHOREGRID_XH2DIST('NSY_OFF_2_Hub_NO_c',IRRRI)=0;
OFFSHOREGRID_XH2DIST(IRRRE,'NSY_OFF_2_Hub_NO_c')=0;
OFFSHOREGRID_XH2DIST('31_DE_OFF_2_Hub_HelWin',IRRRI)=0;
OFFSHOREGRID_XH2DIST(IRRRE,'31_DE_OFF_2_Hub_HelWin')=0;
OFFSHOREGRID_XH2DIST('90_UK_OFF_2_Hub_UKandNL_w',IRRRI)=0;
OFFSHOREGRID_XH2DIST(IRRRE,'90_UK_OFF_2_Hub_UKandNL_w')=0;

* Investment cost = length x offshore new pipeline cost per km x money year conversion, with the study's year steps
XH2INVCOST(YYY,IRRRE,IRRRI)$(OFFSHOREGRID_XH2DIST(IRRRE,IRRRI) AND YYY.VAL GT 2016 AND YYY.VAL LE 2034)
   = OFFSHOREGRID_XH2DIST(IRRRE,IRRRI) * OFFSHOREGRID_XH2INVKM_2030 * OFFSHOREGRID_XH2MONEYCONV;
XH2INVCOST(YYY,IRRRE,IRRRI)$(OFFSHOREGRID_XH2DIST(IRRRE,IRRRI) AND YYY.VAL GT 2034 AND YYY.VAL LE 2039)
   = OFFSHOREGRID_XH2DIST(IRRRE,IRRRI) * OFFSHOREGRID_XH2INVKM_2035 * OFFSHOREGRID_XH2MONEYCONV;
XH2INVCOST(YYY,IRRRE,IRRRI)$(OFFSHOREGRID_XH2DIST(IRRRE,IRRRI) AND YYY.VAL GT 2039 AND YYY.VAL LE 2050)
   = OFFSHOREGRID_XH2DIST(IRRRE,IRRRI) * OFFSHOREGRID_XH2INVKM_2040 * OFFSHOREGRID_XH2MONEYCONV;
