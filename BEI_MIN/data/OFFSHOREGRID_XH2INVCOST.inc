* PARAMETER XH2INVCOST additions from the offshore grid add-on.
* Investment cost in new H2 pipeline capacity to and from offshore hubs (Money/MW, model money = EUR2012).
*
* Read through base/addons/_hooks/xh2invcostadditions.inc, which base/addons/hydrogen/bb4/hydrogen_pardefine.inc
* includes right after HYDROGEN_XH2INVCOST.inc. The hook only includes this file when OFFSHOREGRID=yes,
* so runs with the hydrogen add-on but without the offshore grid add-on never see the hub names.
* This file sits in BEI_base/data, so only the BEI_base scenario reads it. base/data has no copy.
*
* Every connection to or from an offshore hub that can get an electrical cable can in principle also get an H2 pipeline:
* 410 connections (16 North Sea hubs and 18 Baltic Sea hubs). 276 of them are active (8 North Sea hubs are switched off
* in the base data). After the pruning below, 114 of the 276 remain buildable.
* Connections between two onshore regions are NOT touched here (they are in HYDROGEN_XH2INVCOST.inc).
*
* Pipeline length (km) = XLOSS in OFFSHOREGRID_XLOSS.inc / 0.00003 (that file uses 0.3 % loss per 100 km), i.e. the
* same distances as the electrical hub links and the OFFSHOREGRID block of HYDROGEN_XH2LOSS.inc. These lengths are
* great-circle distances from each hub to a fixed point per onshore region (hub-hub links: hub to hub).
*
* REVISION 14 Dec 2026 (supervisor feedback):
* 1) Onshore/offshore mix. Each pipeline is costed as a length-weighted mix of the study's "onshore new" and
*    "offshore new" rates, like the study's own mixed onshore connections in HYDROGEN_XH2INVCOST.inc.
*    Onshore share = part of the straight (great-circle) hub line that lies inside the Balmorel region polygons
*    (base/auxils/plotting_tool/input/geo_files/geojson_files: all modelled regions plus RU (Kaliningrad) and BY),
*    sampled every 0.25 km. The onshore end point of each line is the point per region that reproduces the model
*    lengths (fitted to all hub links of that region; e.g. FIN = 63.57N 27.18E, PL = 51.78N 19.45E, DK2 = 55.44N 11.79E).
*    Hub-hub lines that cross islands or peninsulas (e.g. Zealand, Bornholm, Gotland) get an onshore share too.
*    Result: hub-to-shore lines are 7-92 % onshore (median 35 %); 20 of 200 hub-hub lines cross land.
* 2) Money year. The study's Supplementary Table 1 is taken as EUR2020 and converted to EUR2012 with the
*    euro area HICP (annual average 2012 / 2020 = 76.20 / 81.64 = 0.9333; FRED series CP0000EZ19M086NEST).
*    The onshore pipelines get the same factor in BEI_base/data/HYDROGEN_XH2INVCOST.inc.
* 3) Pruning of redundant pipelines (OFFSHOREGRID_XH2PRUNED below, switch OFFSHOREGRID_XH2PRUNE).
*    A linear model without economies of scale builds many small parallel pipelines when a direct link is only a bit
*    shorter than a route through a neighbouring hub. Rule (greedy t-spanner, t = 1.10):
*    a) every hub keeps its shortest pipeline to an onshore region of its own country (landfall);
*    b) all onshore-onshore pipelines of HYDROGEN_XH2INVCOST.inc (51 pairs among the 13 countries) are kept;
*    c) the remaining hub pipelines are taken from shortest to longest; a pipeline is dropped if the pipelines kept so far
*       already connect its two ends by a route at most 10 % longer (by length).
*    162 of the 276 active hub pipelines are dropped, 114 are kept. Every dropped pipeline has an alternative route
*    through kept pipelines that is at most 10 % longer, so the network stays connected.
*    The value of OFFSHOREGRID_XH2PRUNED is that route's length / the direct length; the route itself is in the comment line.
*    Set OFFSHOREGRID_XH2PRUNE = 0 to allow all 276 again.
*
* COST DATA (Kountouris et al. 2024, Nature Communications 15, 5517, doi:10.1038/s41467-024-49867-w, Supp. Table 1,
*            from the European Hydrogen Backbone 2022 report; all hub pipelines are new pipelines):
*            EUR2020/MW/km      onshore new   offshore new
*            2030 (to 2034)        536.17        902.13
*            2035 (2035-2039)      399.63        676.45      (linear interpolation in the study)
*            2040 (2040-2050)      263.08        450.77      (the study keeps the 2040 cost to 2050)
* XH2INVCOST = length x (onshore share x onshore rate + (1 - onshore share) x offshore rate) x 0.9333
* Losses (0.22 % per 100 km, OFFSHOREGRID_XH2LOSS.inc) and the near-zero variable cost (OFFSHOREGRID_XH2COST.inc) are unchanged.
* No fixed cost per connection (unlike the electrical cables, there is no converter station).
* Backups of the previous versions: BEI_base/backup_h2_2026-12-14 on the model computer and
* h2_hub_pipelines/backup in the project files. Per-link table: h2_hub_pipelines/prof_feedback_2026-12/hub_pipelines_revised.csv.

SCALAR OFFSHOREGRID_XH2ONKM_2030  'Onshore new H2 pipeline, years up to 2034, Kountouris et al. 2024 Supp. Table 1 (EUR2020/MW/km)'  /536.17/;
SCALAR OFFSHOREGRID_XH2ONKM_2035  'Onshore new H2 pipeline, years 2035-2039 (EUR2020/MW/km)'  /399.63/;
SCALAR OFFSHOREGRID_XH2ONKM_2040  'Onshore new H2 pipeline, years 2040-2050 (EUR2020/MW/km)'  /263.08/;
SCALAR OFFSHOREGRID_XH2OFFKM_2030 'Offshore new H2 pipeline, years up to 2034, Kountouris et al. 2024 Supp. Table 1 (EUR2020/MW/km)' /902.13/;
SCALAR OFFSHOREGRID_XH2OFFKM_2035 'Offshore new H2 pipeline, years 2035-2039 (EUR2020/MW/km)' /676.45/;
SCALAR OFFSHOREGRID_XH2OFFKM_2040 'Offshore new H2 pipeline, years 2040-2050 (EUR2020/MW/km)' /450.77/;
SCALAR OFFSHOREGRID_XH2MONEYCONV  'EUR2020 -> EUR2012, euro area HICP 2012/2020 (1 = no conversion)' /0.9333/;
SCALAR OFFSHOREGRID_XH2PRUNE      'Pruning of redundant hub pipelines: 1 = on (drop the pairs in OFFSHOREGRID_XH2PRUNED), 0 = off' /1/;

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

PARAMETER OFFSHOREGRID_XH2ONSHARE(IRRRE,IRRRI) 'Onshore share of the hub pipeline (0-1), from the region polygons; missing = fully offshore'
/
* --- North Sea hubs ---
'31_DE_OFF_2_Hub_BorWin'.'DE4-W'                                 0.350
'31_DE_OFF_2_Hub_BorWin'.'DK1'                                   0.330
'31_DE_OFF_2_Hub_BorWin'.'NL'                                    0.551
'31_DE_OFF_2_Hub_BorWin'.'NO2'                                   0.171
'31_DE_OFF_2_Hub_BorWin'.'UK'                                    0.092
'93_UK_OFF_2_Hub_DoggerBank_e'.'BE'                              0.268
'93_UK_OFF_2_Hub_DoggerBank_e'.'DE4-W'                           0.217
'93_UK_OFF_2_Hub_DoggerBank_e'.'DK1'                             0.144
'93_UK_OFF_2_Hub_DoggerBank_e'.'NL'                              0.255
'93_UK_OFF_2_Hub_DoggerBank_e'.'NO2'                             0.149
'93_UK_OFF_2_Hub_DoggerBank_e'.'UK'                              0.142
'93_UK_OFF_2_Hub_DoggerBank_w'.'BE'                              0.241
'93_UK_OFF_2_Hub_DoggerBank_w'.'DE4-W'                           0.226
'93_UK_OFF_2_Hub_DoggerBank_w'.'DK1'                             0.126
'93_UK_OFF_2_Hub_DoggerBank_w'.'NL'                              0.238
'93_UK_OFF_2_Hub_DoggerBank_w'.'NO2'                             0.134
'93_UK_OFF_2_Hub_DoggerBank_w'.'UK'                              0.181
'31_DE_OFF_2_Hub_DolWin'.'DE4-W'                                 0.565
'31_DE_OFF_2_Hub_DolWin'.'DK1'                                   0.319
'31_DE_OFF_2_Hub_DolWin'.'NL'                                    0.671
'31_DE_OFF_2_Hub_DolWin'.'NO2'                                   0.150
'31_DE_OFF_2_Hub_DolWin'.'UK'                                    0.065
'31_DE_OFF_2_Hub_HelWin'.'DE4-W'                                 0.480
'31_DE_OFF_2_Hub_HelWin'.'DK1'                                   0.417
'31_DE_OFF_2_Hub_HelWin'.'NL'                                    0.555
'31_DE_OFF_2_Hub_HelWin'.'NO2'                                   0.171
'31_DE_OFF_2_Hub_HelWin'.'UK'                                    0.076
'93_UK_OFF_2_Hub_HornSea_e'.'BE'                                 0.297
'93_UK_OFF_2_Hub_HornSea_e'.'DE4-W'                              0.323
'93_UK_OFF_2_Hub_HornSea_e'.'DK1'                                0.148
'93_UK_OFF_2_Hub_HornSea_e'.'NL'                                 0.285
'93_UK_OFF_2_Hub_HornSea_e'.'NO2'                                0.108
'93_UK_OFF_2_Hub_HornSea_e'.'UK'                                 0.171
'93_UK_OFF_2_Hub_HornSea_w'.'BE'                                 0.274
'93_UK_OFF_2_Hub_HornSea_w'.'DE4-W'                              0.297
'93_UK_OFF_2_Hub_HornSea_w'.'DK1'                                0.115
'93_UK_OFF_2_Hub_HornSea_w'.'NL'                                 0.235
'93_UK_OFF_2_Hub_HornSea_w'.'NO2'                                0.111
'93_UK_OFF_2_Hub_HornSea_w'.'UK'                                 0.286
'NSY_OFF_2_Hub_NO_c'.'DE4-W'                                     0.180
'NSY_OFF_2_Hub_NO_c'.'DK1'                                       0.275
'NSY_OFF_2_Hub_NO_c'.'NL'                                        0.229
'NSY_OFF_2_Hub_NO_c'.'NO2'                                       0.255
'NSY_OFF_2_Hub_NO_c'.'UK'                                        0.079
'NSY_OFF_2_Hub_NO_e'.'DE4-W'                                     0.172
'NSY_OFF_2_Hub_NO_e'.'DK1'                                       0.342
'NSY_OFF_2_Hub_NO_e'.'NL'                                        0.243
'NSY_OFF_2_Hub_NO_e'.'NO2'                                       0.382
'NSY_OFF_2_Hub_NO_e'.'UK'                                        0.071
'NSY_OFF_2_Hub_NO_w'.'DE4-W'                                     0.151
'NSY_OFF_2_Hub_NO_w'.'DK1'                                       0.206
'NSY_OFF_2_Hub_NO_w'.'NL'                                        0.197
'NSY_OFF_2_Hub_NO_w'.'NO2'                                       0.216
'NSY_OFF_2_Hub_NO_w'.'UK'                                        0.097
'31_DE_OFF_2_Hub_NorWin'.'DE4-W'                                 0.199
'31_DE_OFF_2_Hub_NorWin'.'DK1'                                   0.271
'31_DE_OFF_2_Hub_NorWin'.'NL'                                    0.390
'31_DE_OFF_2_Hub_NorWin'.'NO2'                                   0.178
'31_DE_OFF_2_Hub_NorWin'.'UK'                                    0.098
'31_DE_OFF_2_Hub_SylWin'.'DE4-W'                                 0.349
'31_DE_OFF_2_Hub_SylWin'.'DK1'                                   0.548
'31_DE_OFF_2_Hub_SylWin'.'NL'                                    0.425
'31_DE_OFF_2_Hub_SylWin'.'NO2'                                   0.197
'31_DE_OFF_2_Hub_SylWin'.'UK'                                    0.076
'NL3_OFF_2_Hub_UKandNL_e'.'BE'                                   0.554
'NL3_OFF_2_Hub_UKandNL_e'.'DK1'                                  0.187
'NL3_OFF_2_Hub_UKandNL_e'.'NL'                                   0.504
'NL3_OFF_2_Hub_UKandNL_e'.'NO2'                                  0.120
'NL3_OFF_2_Hub_UKandNL_e'.'UK'                                   0.173
'90_UK_OFF_2_Hub_UKandNL_w'.'BE'                                 0.418
'90_UK_OFF_2_Hub_UKandNL_w'.'DK1'                                0.167
'90_UK_OFF_2_Hub_UKandNL_w'.'NL'                                 0.358
'90_UK_OFF_2_Hub_UKandNL_w'.'NO2'                                0.115
'90_UK_OFF_2_Hub_UKandNL_w'.'UK'                                 0.235
'31_DE_OFF_2_Hub_WeiWin'.'DE4-W'                                 0.251
'31_DE_OFF_2_Hub_WeiWin'.'DK1'                                   0.374
'31_DE_OFF_2_Hub_WeiWin'.'NL'                                    0.469
'31_DE_OFF_2_Hub_WeiWin'.'NO2'                                   0.189
'31_DE_OFF_2_Hub_WeiWin'.'UK'                                    0.090
'DK_w_OFF_2_Hub_DK_hub'.'DE4-W'                                  0.256
'DK_w_OFF_2_Hub_DK_hub'.'DK1'                                    0.517
'DK_w_OFF_2_Hub_DK_hub'.'NL'                                     0.355
'DK_w_OFF_2_Hub_DK_hub'.'NO2'                                    0.237
'DK_w_OFF_2_Hub_DK_hub'.'UK'                                     0.071
* --- Baltic Sea hubs ---
'DE_hub_1'.'DK_hub_3'                                            0.258
'DE_hub_1'.'EE_hub_2'                                            0.001
'DE_hub_1'.'LT_hub_1'                                            0.043
'DE_hub_1'.'LV_hub_1'                                            0.034
'DE_hub_1'.'SE_hub_3'                                            0.107
'DE_hub_1'.'DE4-E'                                               0.766
'DE_hub_1'.'DE4-N'                                               0.286
'DE_hub_1'.'DK2'                                                 0.300
'DE_hub_1'.'EE'                                                  0.145
'DE_hub_1'.'FIN'                                                 0.467
'DE_hub_1'.'LT'                                                  0.270
'DE_hub_1'.'LV'                                                  0.328
'DE_hub_1'.'PL'                                                  0.765
'DE_hub_1'.'SE4'                                                 0.710
'DK_hub_1'.'DK_hub_3'                                            0.186
'DK_hub_1'.'EE_hub_2'                                            0.212
'DK_hub_1'.'LV_hub_1'                                            0.057
'DK_hub_1'.'PL_hub_1'                                            0.102
'DK_hub_1'.'DE4-E'                                               0.755
'DK_hub_1'.'DE4-N'                                               0.614
'DK_hub_1'.'DK2'                                                 0.586
'DK_hub_1'.'EE'                                                  0.242
'DK_hub_1'.'LT'                                                  0.263
'DK_hub_1'.'LV'                                                  0.283
'DK_hub_1'.'PL'                                                  0.679
'DK_hub_1'.'SE4'                                                 0.846
'DK_hub_2'.'DK_hub_3'                                            0.240
'DK_hub_2'.'EE_hub_2'                                            0.032
'DK_hub_2'.'LT_hub_1'                                            0.038
'DK_hub_2'.'LV_hub_1'                                            0.046
'DK_hub_2'.'SE_hub_3'                                            0.110
'DK_hub_2'.'DE4-E'                                               0.712
'DK_hub_2'.'DE4-N'                                               0.256
'DK_hub_2'.'DK2'                                                 0.259
'DK_hub_2'.'EE'                                                  0.161
'DK_hub_2'.'FIN'                                                 0.420
'DK_hub_2'.'LT'                                                  0.282
'DK_hub_2'.'LV'                                                  0.340
'DK_hub_2'.'PL'                                                  0.765
'DK_hub_2'.'SE4'                                                 0.745
'DK_hub_3'.'DE4-N'                                               0.380
'DK_hub_3'.'DK1'                                                 0.602
'DK_hub_3'.'DK2'                                                 0.351
'DK_hub_3'.'NO1'                                                 0.433
'DK_hub_3'.'NO2'                                                 0.449
'DK_hub_3'.'SE3'                                                 0.740
'DK_hub_3'.'SE4'                                                 0.528
'EE_hub_1'.'EE_hub_2'                                            0.162
'EE_hub_1'.'LV_hub_2'                                            0.136
'EE_hub_1'.'PL_hub_1'                                            0.042
'EE_hub_1'.'SE_hub_3'                                            0.045
'EE_hub_1'.'DE4-E'                                               0.275
'EE_hub_1'.'EE'                                                  0.787
'EE_hub_1'.'FIN'                                                 0.822
'EE_hub_1'.'LV'                                                  0.162
'EE_hub_1'.'SE2'                                                 0.237
'EE_hub_1'.'SE3'                                                 0.454
'EE_hub_1'.'SE4'                                                 0.318
'EE_hub_2'.'LV_hub_2'                                            0.048
'EE_hub_2'.'DE4-E'                                               0.292
'EE_hub_2'.'EE'                                                  0.781
'EE_hub_2'.'FIN'                                                 0.679
'EE_hub_2'.'LV'                                                  0.133
'EE_hub_2'.'PL'                                                  0.495
'EE_hub_2'.'SE2'                                                 0.306
'EE_hub_2'.'SE3'                                                 0.469
'EE_hub_2'.'SE4'                                                 0.384
'FI_hub_1'.'DE4-E'                                               0.301
'FI_hub_1'.'EE'                                                  0.398
'FI_hub_1'.'FIN'                                                 0.798
'FI_hub_1'.'SE2'                                                 0.371
'FI_hub_1'.'SE3'                                                 0.701
'FI_hub_1'.'SE4'                                                 0.456
'FI_hub_2'.'SE_hub_4'                                            0.253
'FI_hub_2'.'DE4-E'                                               0.441
'FI_hub_2'.'EE'                                                  0.266
'FI_hub_2'.'FIN'                                                 0.805
'FI_hub_2'.'PL'                                                  0.304
'FI_hub_2'.'SE2'                                                 0.421
'FI_hub_2'.'SE3'                                                 0.697
'FI_hub_3'.'FIN'                                                 0.795
'FI_hub_3'.'SE1'                                                 0.599
'FI_hub_3'.'SE2'                                                 0.711
'FI_hub_3'.'SE3'                                                 0.323
'FI_hub_4'.'FIN'                                                 0.720
'FI_hub_4'.'PL'                                                  0.236
'FI_hub_4'.'SE1'                                                 0.859
'FI_hub_4'.'SE2'                                                 0.726
'FI_hub_4'.'SE3'                                                 0.476
'LT_hub_1'.'DE4-E'                                               0.656
'LT_hub_1'.'DE4-N'                                               0.148
'LT_hub_1'.'FIN'                                                 0.555
'LT_hub_1'.'LT'                                                  0.800
'LT_hub_1'.'LV'                                                  0.803
'LT_hub_1'.'PL'                                                  0.763
'LT_hub_1'.'SE3'                                                 0.377
'LT_hub_1'.'SE4'                                                 0.349
'LV_hub_1'.'DE4-E'                                               0.360
'LV_hub_1'.'DE4-N'                                               0.094
'LV_hub_1'.'EE'                                                  0.569
'LV_hub_1'.'FIN'                                                 0.612
'LV_hub_1'.'LV'                                                  0.819
'LV_hub_1'.'PL'                                                  0.599
'LV_hub_1'.'SE2'                                                 0.375
'LV_hub_1'.'SE3'                                                 0.369
'LV_hub_1'.'SE4'                                                 0.359
'LV_hub_2'.'EE'                                                  0.490
'LV_hub_2'.'LV'                                                  0.171
'PL_hub_1'.'DE4-E'                                               0.695
'PL_hub_1'.'DE4-N'                                               0.165
'PL_hub_1'.'DK2'                                                 0.139
'PL_hub_1'.'EE'                                                  0.282
'PL_hub_1'.'FIN'                                                 0.405
'PL_hub_1'.'LT'                                                  0.396
'PL_hub_1'.'LV'                                                  0.427
'PL_hub_1'.'PL'                                                  0.917
'PL_hub_1'.'SE3'                                                 0.644
'PL_hub_1'.'SE4'                                                 0.404
'SE_hub_1'.'EE'                                                  0.400
'SE_hub_1'.'FIN'                                                 0.694
'SE_hub_1'.'PL'                                                  0.280
'SE_hub_1'.'SE2'                                                 0.591
'SE_hub_1'.'SE3'                                                 0.658
'SE_hub_2'.'DE4-E'                                               0.364
'SE_hub_2'.'EE'                                                  0.342
'SE_hub_2'.'FIN'                                                 0.754
'SE_hub_2'.'PL'                                                  0.339
'SE_hub_2'.'SE2'                                                 0.434
'SE_hub_2'.'SE3'                                                 0.783
'SE_hub_2'.'SE4'                                                 0.501
'SE_hub_3'.'DE4-E'                                               0.500
'SE_hub_3'.'DE4-N'                                               0.193
'SE_hub_3'.'DK2'                                                 0.336
'SE_hub_3'.'EE'                                                  0.208
'SE_hub_3'.'FIN'                                                 0.413
'SE_hub_3'.'LT'                                                  0.410
'SE_hub_3'.'LV'                                                  0.444
'SE_hub_3'.'PL'                                                  0.783
'SE_hub_3'.'SE3'                                                 0.690
'SE_hub_3'.'SE4'                                                 0.593
'SE_hub_4'.'EE'                                                  0.275
'SE_hub_4'.'FIN'                                                 0.610
'SE_hub_4'.'LT'                                                  0.461
'SE_hub_4'.'LV'                                                  0.261
'SE_hub_4'.'PL'                                                  0.386
'SE_hub_4'.'SE3'                                                 0.883
/;

PARAMETER OFFSHOREGRID_XH2PRUNED(IRRRE,IRRRI) 'Redundant hub pipelines (t = 1.10): length of the best route through kept pipelines / direct length'
/
* --- North Sea hubs ---
* 268 km direct; instead via: 31_DE_OFF_2_Hub_BorWin > DK_w_OFF_2_Hub_DK_hub > DK1
'31_DE_OFF_2_Hub_BorWin'.'DK1'                                   1.063
* 284 km direct; instead via: 31_DE_OFF_2_Hub_BorWin > 31_DE_OFF_2_Hub_NorWin > NSY_OFF_2_Hub_NO_w
'31_DE_OFF_2_Hub_BorWin'.'NSY_OFF_2_Hub_NO_w'                    1.009
* 299 km direct; instead via: 31_DE_OFF_2_Hub_BorWin > 31_DE_OFF_2_Hub_NorWin > 93_UK_OFF_2_Hub_DoggerBank_w
'31_DE_OFF_2_Hub_BorWin'.'93_UK_OFF_2_Hub_DoggerBank_w'          1.053
* 466 km direct; instead via: 31_DE_OFF_2_Hub_BorWin > 93_UK_OFF_2_Hub_HornSea_w > UK
'31_DE_OFF_2_Hub_BorWin'.'UK'                                    1.061
* 490 km direct; instead via: 31_DE_OFF_2_Hub_BorWin > DK_w_OFF_2_Hub_DK_hub > NO2
'31_DE_OFF_2_Hub_BorWin'.'NO2'                                   1.022
* 280 km direct; instead via: 31_DE_OFF_2_Hub_NorWin > DK_w_OFF_2_Hub_DK_hub > DK1
'31_DE_OFF_2_Hub_NorWin'.'DK1'                                   1.002
* 434 km direct; instead via: 31_DE_OFF_2_Hub_NorWin > 93_UK_OFF_2_Hub_HornSea_w > UK
'31_DE_OFF_2_Hub_NorWin'.'UK'                                    1.026
* 443 km direct; instead via: 31_DE_OFF_2_Hub_NorWin > NSY_OFF_2_Hub_NO_e > NO2
'31_DE_OFF_2_Hub_NorWin'.'NO2'                                   1.006
* 342 km direct; instead via: 93_UK_OFF_2_Hub_DoggerBank_w > NSY_OFF_2_Hub_NO_w > NSY_OFF_2_Hub_NO_e
'93_UK_OFF_2_Hub_DoggerBank_w'.'NSY_OFF_2_Hub_NO_e'              1.033
* 364 km direct; instead via: 93_UK_OFF_2_Hub_DoggerBank_w > 31_DE_OFF_2_Hub_NorWin > DK_w_OFF_2_Hub_DK_hub
'93_UK_OFF_2_Hub_DoggerBank_w'.'DK_w_OFF_2_Hub_DK_hub'           1.050
* 393 km direct; instead via: 93_UK_OFF_2_Hub_DoggerBank_w > NL3_OFF_2_Hub_UKandNL_e > NL
'93_UK_OFF_2_Hub_DoggerBank_w'.'NL'                              1.036
* 485 km direct; instead via: 93_UK_OFF_2_Hub_DoggerBank_w > 31_DE_OFF_2_Hub_NorWin > DK_w_OFF_2_Hub_DK_hub > DK1
'93_UK_OFF_2_Hub_DoggerBank_w'.'DK1'                             1.043
* 499 km direct; instead via: 93_UK_OFF_2_Hub_DoggerBank_w > NL3_OFF_2_Hub_UKandNL_e > BE
'93_UK_OFF_2_Hub_DoggerBank_w'.'BE'                              1.006
* 525 km direct; instead via: 93_UK_OFF_2_Hub_DoggerBank_w > 31_DE_OFF_2_Hub_NorWin > DE4-W
'93_UK_OFF_2_Hub_DoggerBank_w'.'DE4-W'                           1.039
* 541 km direct; instead via: 93_UK_OFF_2_Hub_DoggerBank_w > NSY_OFF_2_Hub_NO_w > NO2
'93_UK_OFF_2_Hub_DoggerBank_w'.'NO2'                             1.000
* 308 km direct; instead via: 93_UK_OFF_2_Hub_HornSea_w > 93_UK_OFF_2_Hub_DoggerBank_w > NSY_OFF_2_Hub_NO_w
'93_UK_OFF_2_Hub_HornSea_w'.'NSY_OFF_2_Hub_NO_w'                 1.020
* 337 km direct; instead via: 93_UK_OFF_2_Hub_HornSea_w > NL3_OFF_2_Hub_UKandNL_e > NL
'93_UK_OFF_2_Hub_HornSea_w'.'NL'                                 1.003
* 413 km direct; instead via: 93_UK_OFF_2_Hub_HornSea_w > NL3_OFF_2_Hub_UKandNL_e > BE
'93_UK_OFF_2_Hub_HornSea_w'.'BE'                                 1.050
* 425 km direct; instead via: 93_UK_OFF_2_Hub_HornSea_w > 31_DE_OFF_2_Hub_NorWin > DK_w_OFF_2_Hub_DK_hub
'93_UK_OFF_2_Hub_HornSea_w'.'DK_w_OFF_2_Hub_DK_hub'              1.005
* 436 km direct; instead via: 93_UK_OFF_2_Hub_HornSea_w > 93_UK_OFF_2_Hub_DoggerBank_w > NSY_OFF_2_Hub_NO_w > NSY_OFF_2_Hub_NO_e
'93_UK_OFF_2_Hub_HornSea_w'.'NSY_OFF_2_Hub_NO_e'                 1.064
* 522 km direct; instead via: 93_UK_OFF_2_Hub_HornSea_w > NL3_OFF_2_Hub_UKandNL_e > NL > DE4-W
'93_UK_OFF_2_Hub_HornSea_w'.'DE4-W'                              1.045
* 548 km direct; instead via: 93_UK_OFF_2_Hub_HornSea_w > 31_DE_OFF_2_Hub_NorWin > DK_w_OFF_2_Hub_DK_hub > DK1
'93_UK_OFF_2_Hub_HornSea_w'.'DK1'                                1.004
* 643 km direct; instead via: 93_UK_OFF_2_Hub_HornSea_w > 93_UK_OFF_2_Hub_DoggerBank_w > NSY_OFF_2_Hub_NO_w > NO2
'93_UK_OFF_2_Hub_HornSea_w'.'NO2'                                1.014
* 402 km direct; instead via: DK_w_OFF_2_Hub_DK_hub > 31_DE_OFF_2_Hub_BorWin > NL
'DK_w_OFF_2_Hub_DK_hub'.'NL'                                     1.006
* 586 km direct; instead via: DK_w_OFF_2_Hub_DK_hub > 31_DE_OFF_2_Hub_NorWin > 93_UK_OFF_2_Hub_HornSea_w > UK
'DK_w_OFF_2_Hub_DK_hub'.'UK'                                     1.028
* 390 km direct; instead via: NL3_OFF_2_Hub_UKandNL_e > 31_DE_OFF_2_Hub_BorWin > DK_w_OFF_2_Hub_DK_hub
'NL3_OFF_2_Hub_UKandNL_e'.'DK_w_OFF_2_Hub_DK_hub'                1.021
* 503 km direct; instead via: NL3_OFF_2_Hub_UKandNL_e > 31_DE_OFF_2_Hub_BorWin > DK_w_OFF_2_Hub_DK_hub > DK1
'NL3_OFF_2_Hub_UKandNL_e'.'DK1'                                  1.035
* 685 km direct; instead via: NL3_OFF_2_Hub_UKandNL_e > 31_DE_OFF_2_Hub_NorWin > NSY_OFF_2_Hub_NO_e > NO2
'NL3_OFF_2_Hub_UKandNL_e'.'NO2'                                  1.008
* 466 km direct; instead via: NSY_OFF_2_Hub_NO_e > DK_w_OFF_2_Hub_DK_hub > DE4-W
'NSY_OFF_2_Hub_NO_e'.'DE4-W'                                     1.002
* 471 km direct; instead via: NSY_OFF_2_Hub_NO_e > 31_DE_OFF_2_Hub_NorWin > NL3_OFF_2_Hub_UKandNL_e
'NSY_OFF_2_Hub_NO_e'.'NL3_OFF_2_Hub_UKandNL_e'                   1.011
* 527 km direct; instead via: NSY_OFF_2_Hub_NO_e > 31_DE_OFF_2_Hub_NorWin > NL
'NSY_OFF_2_Hub_NO_e'.'NL'                                        1.006
* 535 km direct; instead via: NSY_OFF_2_Hub_NO_e > NSY_OFF_2_Hub_NO_w > UK
'NSY_OFF_2_Hub_NO_e'.'UK'                                        1.000
* 343 km direct; instead via: NSY_OFF_2_Hub_NO_w > DK_w_OFF_2_Hub_DK_hub > DK1
'NSY_OFF_2_Hub_NO_w'.'DK1'                                       1.076
* 484 km direct; instead via: NSY_OFF_2_Hub_NO_w > 31_DE_OFF_2_Hub_NorWin > NL
'NSY_OFF_2_Hub_NO_w'.'NL'                                        1.027
* 505 km direct; instead via: NSY_OFF_2_Hub_NO_w > 31_DE_OFF_2_Hub_NorWin > DE4-W
'NSY_OFF_2_Hub_NO_w'.'DE4-W'                                     1.023
* --- Baltic Sea hubs ---
* 148 km direct; instead via: DE_hub_1 > DK_hub_1 > DK2
'DE_hub_1'.'DK2'                                                 1.001
* 206 km direct; instead via: DE_hub_1 > DK_hub_2 > PL_hub_1
'DE_hub_1'.'PL_hub_1'                                            1.002
* 231 km direct; instead via: DE_hub_1 > DK_hub_2 > SE_hub_3
'DE_hub_1'.'SE_hub_3'                                            1.002
* 232 km direct; instead via: DE_hub_1 > DK_hub_2 > SE4
'DE_hub_1'.'SE4'                                                 1.095
* 285 km direct; instead via: DE_hub_1 > DK_hub_1 > DK2 > DK_hub_3
'DE_hub_1'.'DK_hub_3'                                            1.096
* 426 km direct; instead via: DE_hub_1 > DK_hub_2 > SE_hub_3 > LT_hub_1
'DE_hub_1'.'LT_hub_1'                                            1.005
* 503 km direct; instead via: DE_hub_1 > DK_hub_2 > PL
'DE_hub_1'.'PL'                                                  1.027
* 506 km direct; instead via: DE_hub_1 > DK_hub_2 > SE_hub_3 > LV_hub_1
'DE_hub_1'.'LV_hub_1'                                            1.009
* 587 km direct; instead via: DE_hub_1 > DK_hub_2 > SE_hub_3 > LV_hub_1 > EE_hub_2
'DE_hub_1'.'EE_hub_2'                                            1.084
* 645 km direct; instead via: DE_hub_1 > DK_hub_2 > SE_hub_3 > LT_hub_1 > LT
'DE_hub_1'.'LT'                                                  1.035
* 680 km direct; instead via: DE_hub_1 > DK_hub_2 > SE_hub_3 > LT_hub_1 > LV
'DE_hub_1'.'LV'                                                  1.010
* 830 km direct; instead via: DE_hub_1 > DK_hub_2 > SE_hub_3 > LV_hub_1 > EE
'DE_hub_1'.'EE'                                                  1.011
* 1228 km direct; instead via: DE_hub_1 > DK_hub_2 > SE_hub_3 > FI_hub_1 > FIN
'DE_hub_1'.'FIN'                                                 1.042
* 100 km direct; instead via: DK_hub_1 > DE_hub_1 > DK_hub_2
'DK_hub_1'.'DK_hub_2'                                            1.053
* 220 km direct; instead via: DK_hub_1 > DK2 > DK_hub_3
'DK_hub_1'.'DK_hub_3'                                            1.070
* 273 km direct; instead via: DK_hub_1 > DE_hub_1 > DK_hub_2 > PL_hub_1
'DK_hub_1'.'PL_hub_1'                                            1.033
* 286 km direct; instead via: DK_hub_1 > DE_hub_1 > DK_hub_2 > SE_hub_3
'DK_hub_1'.'SE_hub_3'                                            1.074
* 483 km direct; instead via: DK_hub_1 > DE_hub_1 > DK_hub_2 > SE_hub_3 > LT_hub_1
'DK_hub_1'.'LT_hub_1'                                            1.044
* 550 km direct; instead via: DK_hub_1 > DE_hub_1 > DK_hub_2 > SE_hub_3 > LV_hub_1
'DK_hub_1'.'LV_hub_1'                                            1.066
* 577 km direct; instead via: DK_hub_1 > DE_hub_1 > DK_hub_2 > PL
'DK_hub_1'.'PL'                                                  1.027
* 619 km direct; instead via: DK_hub_1 > SE4 > EE_hub_2
'DK_hub_1'.'EE_hub_2'                                            1.081
* 709 km direct; instead via: DK_hub_1 > DE_hub_1 > DK_hub_2 > SE_hub_3 > LT_hub_1 > LT
'DK_hub_1'.'LT'                                                  1.049
* 731 km direct; instead via: DK_hub_1 > DE_hub_1 > DK_hub_2 > SE_hub_3 > LT_hub_1 > LV
'DK_hub_1'.'LV'                                                  1.043
* 868 km direct; instead via: DK_hub_1 > DE_hub_1 > DK_hub_2 > SE_hub_3 > LV_hub_1 > EE
'DK_hub_1'.'EE'                                                  1.054
* 293 km direct; instead via: DK_hub_2 > DE_hub_1 > DE4-N
'DK_hub_2'.'DE4-N'                                               1.000
* 355 km direct; instead via: DK_hub_2 > DE_hub_1 > DE4-E
'DK_hub_2'.'DE4-E'                                               1.024
* 397 km direct; instead via: DK_hub_2 > SE_hub_3 > LT_hub_1
'DK_hub_2'.'LT_hub_1'                                            1.005
* 478 km direct; instead via: DK_hub_2 > SE_hub_3 > LV_hub_1
'DK_hub_2'.'LV_hub_1'                                            1.007
* 561 km direct; instead via: DK_hub_2 > SE_hub_3 > LV_hub_1 > EE_hub_2
'DK_hub_2'.'EE_hub_2'                                            1.082
* 616 km direct; instead via: DK_hub_2 > SE_hub_3 > LT_hub_1 > LT
'DK_hub_2'.'LT'                                                  1.037
* 651 km direct; instead via: DK_hub_2 > SE_hub_3 > LT_hub_1 > LV
'DK_hub_2'.'LV'                                                  1.010
* 803 km direct; instead via: DK_hub_2 > SE_hub_3 > LV_hub_1 > EE
'DK_hub_2'.'EE'                                                  1.009
* 1206 km direct; instead via: DK_hub_2 > SE_hub_3 > FI_hub_1 > FIN
'DK_hub_2'.'FIN'                                                 1.037
* 318 km direct; instead via: DK_hub_3 > DK1 > DE4-N
'DK_hub_3'.'DE4-N'                                               1.078
* 181 km direct; instead via: EE_hub_1 > FI_hub_1 > SE_hub_2
'EE_hub_1'.'SE_hub_2'                                            1.035
* 254 km direct; instead via: EE_hub_1 > LV_hub_2 > LV
'EE_hub_1'.'LV'                                                  1.013
* 383 km direct; instead via: EE_hub_1 > FI_hub_2 > SE_hub_1
'EE_hub_1'.'SE_hub_1'                                            1.005
* 476 km direct; instead via: EE_hub_1 > FI_hub_1 > SE_hub_2 > SE3
'EE_hub_1'.'SE3'                                                 1.020
* 517 km direct; instead via: EE_hub_1 > EE_hub_2 > LV_hub_1 > SE_hub_3
'EE_hub_1'.'SE_hub_3'                                            1.059
* 579 km direct; instead via: EE_hub_1 > EE_hub_2 > LV_hub_1 > SE_hub_3 > PL_hub_1
'EE_hub_1'.'PL_hub_1'                                            1.068
* 579 km direct; instead via: EE_hub_1 > EE_hub_2 > SE4
'EE_hub_1'.'SE4'                                                 1.035
* 614 km direct; instead via: EE_hub_1 > FI_hub_2 > SE_hub_1 > SE2
'EE_hub_1'.'SE2'                                                 1.005
* 1050 km direct; instead via: EE_hub_1 > EE_hub_2 > LV_hub_1 > SE_hub_3 > PL_hub_1 > DE4-E
'EE_hub_1'.'DE4-E'                                               1.047
* 217 km direct; instead via: EE_hub_2 > LV_hub_2 > LV
'EE_hub_2'.'LV'                                                  1.028
* 255 km direct; instead via: EE_hub_2 > LV_hub_1 > LT_hub_1
'EE_hub_2'.'LT_hub_1'                                            1.003
* 284 km direct; instead via: EE_hub_2 > FI_hub_1 > FI_hub_2
'EE_hub_2'.'FI_hub_2'                                            1.002
* 374 km direct; instead via: EE_hub_2 > LV_hub_1 > SE_hub_3
'EE_hub_2'.'SE_hub_3'                                            1.081
* 415 km direct; instead via: EE_hub_2 > SE_hub_4 > SE3
'EE_hub_2'.'SE3'                                                 1.029
* 436 km direct; instead via: EE_hub_2 > LV_hub_1 > SE_hub_3 > PL_hub_1
'EE_hub_2'.'PL_hub_1'                                            1.090
* 439 km direct; instead via: EE_hub_2 > FI_hub_1 > FI_hub_2 > SE_hub_1
'EE_hub_2'.'SE_hub_1'                                            1.013
* 565 km direct; instead via: EE_hub_2 > FI_hub_1 > FI_hub_2 > FI_hub_4
'EE_hub_2'.'FI_hub_4'                                            1.010
* 657 km direct; instead via: EE_hub_2 > FI_hub_1 > FI_hub_2 > SE_hub_1 > SE2
'EE_hub_2'.'SE2'                                                 1.031
* 679 km direct; instead via: EE_hub_2 > EE_hub_1 > FIN
'EE_hub_2'.'FIN'                                                 1.009
* 720 km direct; instead via: EE_hub_2 > LV_hub_1 > LT_hub_1 > PL
'EE_hub_2'.'PL'                                                  1.002
* 908 km direct; instead via: EE_hub_2 > LV_hub_1 > SE_hub_3 > PL_hub_1 > DE4-E
'EE_hub_2'.'DE4-E'                                               1.054
* 221 km direct; instead via: FI_hub_1 > SE_hub_2 > SE_hub_4
'FI_hub_1'.'SE_hub_4'                                            1.013
* 266 km direct; instead via: FI_hub_1 > FI_hub_2 > SE_hub_1
'FI_hub_1'.'SE_hub_1'                                            1.019
* 293 km direct; instead via: FI_hub_1 > EE_hub_2 > LV_hub_1
'FI_hub_1'.'LV_hub_1'                                            1.021
* 297 km direct; instead via: FI_hub_1 > EE_hub_1 > EE
'FI_hub_1'.'EE'                                                  1.005
* 337 km direct; instead via: FI_hub_1 > SE_hub_2 > SE3
'FI_hub_1'.'SE3'                                                 1.004
* 397 km direct; instead via: FI_hub_1 > FI_hub_2 > FI_hub_4
'FI_hub_1'.'FI_hub_4'                                            1.003
* 416 km direct; instead via: FI_hub_1 > EE_hub_2 > LV_hub_1 > LT_hub_1
'FI_hub_1'.'LT_hub_1'                                            1.031
* 488 km direct; instead via: FI_hub_1 > SE_hub_2 > SE4
'FI_hub_1'.'SE4'                                                 1.006
* 489 km direct; instead via: FI_hub_1 > FI_hub_2 > SE_hub_1 > SE2
'FI_hub_1'.'SE2'                                                 1.031
* 558 km direct; instead via: FI_hub_1 > SE_hub_3 > PL_hub_1
'FI_hub_1'.'PL_hub_1'                                            1.003
* 1002 km direct; instead via: FI_hub_1 > SE_hub_2 > SE4 > DE4-E
'FI_hub_1'.'DE4-E'                                               1.006
* 290 km direct; instead via: FI_hub_2 > SE_hub_2 > SE_hub_4
'FI_hub_2'.'SE_hub_4'                                            1.062
* 357 km direct; instead via: FI_hub_2 > EE_hub_1 > EE
'FI_hub_2'.'EE'                                                  1.052
* 389 km direct; instead via: FI_hub_2 > SE_hub_1 > SE2
'FI_hub_2'.'SE2'                                                 1.007
* 405 km direct; instead via: FI_hub_2 > FI_hub_1 > EE_hub_2 > LV_hub_1
'FI_hub_2'.'LV_hub_1'                                            1.015
* 527 km direct; instead via: FI_hub_2 > FI_hub_1 > EE_hub_2 > LV_hub_1 > LT_hub_1
'FI_hub_2'.'LT_hub_1'                                            1.026
* 657 km direct; instead via: FI_hub_2 > FI_hub_1 > SE_hub_3 > PL_hub_1
'FI_hub_2'.'PL_hub_1'                                            1.022
* 990 km direct; instead via: FI_hub_2 > FI_hub_1 > EE_hub_2 > LV_hub_1 > LT_hub_1 > PL
'FI_hub_2'.'PL'                                                  1.017
* 1085 km direct; instead via: FI_hub_2 > SE_hub_2 > SE4 > DE4-E
'FI_hub_2'.'DE4-E'                                               1.006
* 433 km direct; instead via: FI_hub_3 > FI_hub_4 > SE_hub_1
'FI_hub_3'.'SE_hub_1'                                            1.001
* 783 km direct; instead via: FI_hub_3 > FI_hub_4 > SE_hub_1 > SE3
'FI_hub_3'.'SE3'                                                 1.003
* 409 km direct; instead via: FI_hub_4 > FI_hub_2 > SE_hub_2
'FI_hub_4'.'SE_hub_2'                                            1.002
* 526 km direct; instead via: FI_hub_4 > SE_hub_1 > SE3
'FI_hub_4'.'SE3'                                                 1.004
* 689 km direct; instead via: FI_hub_4 > FI_hub_2 > FI_hub_1 > EE_hub_2 > LV_hub_1
'FI_hub_4'.'LV_hub_1'                                            1.012
* 813 km direct; instead via: FI_hub_4 > FI_hub_2 > FI_hub_1 > EE_hub_2 > LV_hub_1 > LT_hub_1
'FI_hub_4'.'LT_hub_1'                                            1.018
* 1276 km direct; instead via: FI_hub_4 > FI_hub_2 > FI_hub_1 > EE_hub_2 > LV_hub_1 > LT_hub_1 > PL
'FI_hub_4'.'PL'                                                  1.013
* 405 km direct; instead via: LT_hub_1 > SE_hub_3 > SE4
'LT_hub_1'.'SE4'                                                 1.093
* 407 km direct; instead via: LT_hub_1 > LV_hub_1 > EE_hub_2 > SE_hub_2
'LT_hub_1'.'SE_hub_2'                                            1.066
* 670 km direct; instead via: LT_hub_1 > LV_hub_1 > EE_hub_2 > FI_hub_1 > FI_hub_2 > SE_hub_1
'LT_hub_1'.'SE_hub_1'                                            1.045
* 690 km direct; instead via: LT_hub_1 > SE_hub_3 > DK_hub_2 > DE_hub_1 > DE4-N
'LT_hub_1'.'DE4-N'                                               1.003
* 708 km direct; instead via: LT_hub_1 > PL_hub_1 > DE4-E
'LT_hub_1'.'DE4-E'                                               1.004
* 931 km direct; instead via: LT_hub_1 > LV_hub_1 > EE_hub_2 > EE_hub_1 > FIN
'LT_hub_1'.'FIN'                                                 1.012
* 289 km direct; instead via: LV_hub_1 > EE_hub_2 > SE_hub_2
'LV_hub_1'.'SE_hub_2'                                            1.051
* 332 km direct; instead via: LV_hub_1 > SE_hub_3 > PL_hub_1
'LV_hub_1'.'PL_hub_1'                                            1.054
* 463 km direct; instead via: LV_hub_1 > SE_hub_4 > SE3
'LV_hub_1'.'SE3'                                                 1.000
* 554 km direct; instead via: LV_hub_1 > EE_hub_2 > FI_hub_1 > FI_hub_2 > SE_hub_1
'LV_hub_1'.'SE_hub_1'                                            1.029
* 594 km direct; instead via: LV_hub_1 > LT_hub_1 > PL
'LV_hub_1'.'PL'                                                  1.002
* 763 km direct; instead via: LV_hub_1 > EE_hub_2 > FI_hub_1 > FI_hub_2 > SE_hub_1 > SE2
'LV_hub_1'.'SE2'                                                 1.052
* 763 km direct; instead via: LV_hub_1 > SE_hub_3 > DK_hub_2 > DE_hub_1 > DE4-N
'LV_hub_1'.'DE4-N'                                               1.014
* 801 km direct; instead via: LV_hub_1 > EE_hub_2 > EE_hub_1 > FIN
'LV_hub_1'.'FIN'                                                 1.013
* 811 km direct; instead via: LV_hub_1 > SE_hub_3 > PL_hub_1 > DE4-E
'LV_hub_1'.'DE4-E'                                               1.023
* 338 km direct; instead via: PL_hub_1 > DK_hub_2 > DK2
'PL_hub_1'.'DK2'                                                 1.027
* 391 km direct; instead via: PL_hub_1 > SE_hub_3 > SE_hub_4
'PL_hub_1'.'SE_hub_4'                                            1.001
* 439 km direct; instead via: PL_hub_1 > LT_hub_1 > LT
'PL_hub_1'.'LT'                                                  1.069
* 468 km direct; instead via: PL_hub_1 > DK_hub_2 > DE_hub_1 > DE4-N
'PL_hub_1'.'DE4-N'                                               1.005
* 488 km direct; instead via: PL_hub_1 > LT_hub_1 > LV
'PL_hub_1'.'LV'                                                  1.000
* 522 km direct; instead via: PL_hub_1 > SE_hub_3 > SE3
'PL_hub_1'.'SE3'                                                 1.013
* 535 km direct; instead via: PL_hub_1 > SE_hub_3 > SE_hub_4 > SE_hub_2
'PL_hub_1'.'SE_hub_2'                                            1.076
* 660 km direct; instead via: PL_hub_1 > SE_hub_3 > LV_hub_1 > EE
'PL_hub_1'.'EE'                                                  1.027
* 1109 km direct; instead via: PL_hub_1 > SE_hub_3 > FI_hub_1 > FIN
'PL_hub_1'.'FIN'                                                 1.009
* 265 km direct; instead via: SE_hub_1 > FI_hub_2 > SE_hub_2
'SE_hub_1'.'SE_hub_2'                                            1.067
* 470 km direct; instead via: SE_hub_1 > FI_hub_4 > FIN
'SE_hub_1'.'FIN'                                                 1.085
* 505 km direct; instead via: SE_hub_1 > FI_hub_2 > EE_hub_1 > EE
'SE_hub_1'.'EE'                                                  1.060
* 1127 km direct; instead via: SE_hub_1 > FI_hub_2 > FI_hub_1 > EE_hub_2 > LV_hub_1 > LT_hub_1 > PL
'SE_hub_1'.'PL'                                                  1.035
* 331 km direct; instead via: SE_hub_2 > FI_hub_1 > EE_hub_1 > EE
'SE_hub_2'.'EE'                                                  1.020
* 465 km direct; instead via: SE_hub_2 > SE_hub_4 > SE_hub_3
'SE_hub_2'.'SE_hub_3'                                            1.085
* 479 km direct; instead via: SE_hub_2 > FI_hub_2 > SE_hub_1 > SE2
'SE_hub_2'.'SE2'                                                 1.076
* 590 km direct; instead via: SE_hub_2 > FI_hub_1 > FIN
'SE_hub_2'.'FIN'                                                 1.014
* 868 km direct; instead via: SE_hub_2 > EE_hub_2 > LV_hub_1 > LT_hub_1 > PL
'SE_hub_2'.'PL'                                                  1.036
* 972 km direct; instead via: SE_hub_2 > SE4 > DE4-E
'SE_hub_2'.'DE4-E'                                               0.997
* 342 km direct; instead via: SE_hub_3 > DK_hub_2 > DK2
'SE_hub_3'.'DK2'                                                 1.088
* 427 km direct; instead via: SE_hub_3 > LT_hub_1 > LT
'SE_hub_3'.'LT'                                                  1.023
* 449 km direct; instead via: SE_hub_3 > LT_hub_1 > LV
'SE_hub_3'.'LV'                                                  1.014
* 453 km direct; instead via: SE_hub_3 > PL_hub_1 > PL
'SE_hub_3'.'PL'                                                  1.021
* 494 km direct; instead via: SE_hub_3 > DK_hub_2 > DE_hub_1 > DE4-N
'SE_hub_3'.'DE4-N'                                               1.003
* 534 km direct; instead via: SE_hub_3 > PL_hub_1 > DE4-E
'SE_hub_3'.'DE4-E'                                               1.032
* 607 km direct; instead via: SE_hub_3 > LV_hub_1 > EE
'SE_hub_3'.'EE'                                                  1.001
* 1043 km direct; instead via: SE_hub_3 > FI_hub_1 > FIN
'SE_hub_3'.'FIN'                                                 1.005
* 437 km direct; instead via: SE_hub_4 > EE_hub_2 > LV_hub_2 > LV
'SE_hub_4'.'LV'                                                  1.041
* 469 km direct; instead via: SE_hub_4 > EE_hub_1 > EE
'SE_hub_4'.'EE'                                                  1.018
* 761 km direct; instead via: SE_hub_4 > SE_hub_3 > PL_hub_1 > PL
'SE_hub_4'.'PL'                                                  1.029
* 771 km direct; instead via: SE_hub_4 > SE_hub_2 > FI_hub_1 > FIN
'SE_hub_4'.'FIN'                                                 1.015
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

* Same onshore share and pruning in both directions
OFFSHOREGRID_XH2ONSHARE(IRRRE,IRRRI)$(NOT OFFSHOREGRID_XH2ONSHARE(IRRRE,IRRRI)) = OFFSHOREGRID_XH2ONSHARE(IRRRI,IRRRE);
OFFSHOREGRID_XH2PRUNED(IRRRE,IRRRI)$(NOT OFFSHOREGRID_XH2PRUNED(IRRRE,IRRRI)) = OFFSHOREGRID_XH2PRUNED(IRRRI,IRRRE);

* Pruning: redundant hub pipelines get no length, hence no cost, hence cannot be built (XH2INVCOST = 0 means no investment)
OFFSHOREGRID_XH2DIST(IRRRE,IRRRI)$(OFFSHOREGRID_XH2PRUNE AND OFFSHOREGRID_XH2PRUNED(IRRRE,IRRRI)) = 0;
XH2INVCOST(YYY,IRRRE,IRRRI)$(OFFSHOREGRID_XH2PRUNE AND OFFSHOREGRID_XH2PRUNED(IRRRE,IRRRI) AND YYY.VAL GT 2016) = 0;

* Investment cost = length x (onshore share x onshore rate + offshore share x offshore rate) x money year conversion
XH2INVCOST(YYY,IRRRE,IRRRI)$(OFFSHOREGRID_XH2DIST(IRRRE,IRRRI) AND YYY.VAL GT 2016 AND YYY.VAL LE 2034)
   = OFFSHOREGRID_XH2DIST(IRRRE,IRRRI) * OFFSHOREGRID_XH2MONEYCONV
   * (OFFSHOREGRID_XH2ONSHARE(IRRRE,IRRRI) * OFFSHOREGRID_XH2ONKM_2030 + (1 - OFFSHOREGRID_XH2ONSHARE(IRRRE,IRRRI)) * OFFSHOREGRID_XH2OFFKM_2030);
XH2INVCOST(YYY,IRRRE,IRRRI)$(OFFSHOREGRID_XH2DIST(IRRRE,IRRRI) AND YYY.VAL GT 2034 AND YYY.VAL LE 2039)
   = OFFSHOREGRID_XH2DIST(IRRRE,IRRRI) * OFFSHOREGRID_XH2MONEYCONV
   * (OFFSHOREGRID_XH2ONSHARE(IRRRE,IRRRI) * OFFSHOREGRID_XH2ONKM_2035 + (1 - OFFSHOREGRID_XH2ONSHARE(IRRRE,IRRRI)) * OFFSHOREGRID_XH2OFFKM_2035);
XH2INVCOST(YYY,IRRRE,IRRRI)$(OFFSHOREGRID_XH2DIST(IRRRE,IRRRI) AND YYY.VAL GT 2039 AND YYY.VAL LE 2050)
   = OFFSHOREGRID_XH2DIST(IRRRE,IRRRI) * OFFSHOREGRID_XH2MONEYCONV
   * (OFFSHOREGRID_XH2ONSHARE(IRRRE,IRRRI) * OFFSHOREGRID_XH2ONKM_2040 + (1 - OFFSHOREGRID_XH2ONSHARE(IRRRE,IRRRI)) * OFFSHOREGRID_XH2OFFKM_2040);
