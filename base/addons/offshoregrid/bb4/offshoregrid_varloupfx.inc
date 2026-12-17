*Offshore grid add-on: bounds (.lo, .up, .fx) on variables, set just before each solve.
*Reached through base/addons/_hooks/varloupfx.inc when OFFSHOREGRID=yes (bb4 only).
*The bounds are scenario specific: a scenario that needs them has OFFSHOREGRID_VARLOUPFX.inc in its own data
*folder (BEI_min does, for the minimum export cables of Bornholm Energy Island). Without that file, and with no
*copy in base/data, nothing is read and the run is unchanged.

$if     EXIST '../data/OFFSHOREGRID_VARLOUPFX.inc' $INCLUDE         '../data/OFFSHOREGRID_VARLOUPFX.inc';
$if not EXIST '../data/OFFSHOREGRID_VARLOUPFX.inc' $if EXIST '../../base/data/OFFSHOREGRID_VARLOUPFX.inc' $INCLUDE '../../base/data/OFFSHOREGRID_VARLOUPFX.inc';
