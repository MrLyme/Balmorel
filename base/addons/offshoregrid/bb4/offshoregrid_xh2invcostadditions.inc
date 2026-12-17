*Offshore grid add-on: XH2INVCOST for H2 pipelines to and from the offshore hubs.
*Only reached through base/addons/_hooks/xh2invcostadditions.inc, i.e. when both HYDROGEN and OFFSHOREGRID are active.
*The data are scenario specific: a scenario that wants hub H2 pipelines has OFFSHOREGRID_XH2INVCOST.inc in its own data
*folder (BEI_base does). Without that file, and with no copy in base/data, nothing is added and the run is unchanged.
*No $onmulti/$offmulti here: this is read inside the $onmulti block of hydrogen_pardefine.inc, and an $offmulti
*here would switch it off for the hydrogen files read after this one. The data file does not need it: it only
*declares its own helper symbols and assigns values (no second data statement for an existing parameter).

$if     EXIST '../data/OFFSHOREGRID_XH2INVCOST.inc' $INCLUDE         '../data/OFFSHOREGRID_XH2INVCOST.inc';
$if not EXIST '../data/OFFSHOREGRID_XH2INVCOST.inc' $if EXIST '../../base/data/OFFSHOREGRID_XH2INVCOST.inc' $INCLUDE '../../base/data/OFFSHOREGRID_XH2INVCOST.inc';
