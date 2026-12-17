* ---------------------------------------------------------------------------------------------
* BEI_P2X scenario (Bornholm Energy Island = offshore hub region DK_hub_2), written 16 Dec 2026 (version 2: 2030 cables fixed at 3.2 GW).
* Both scenarios start from BEI_base and share these changes:
*   - Wind on DK_hub_2: at least 3000 MW from 2030 (FKMIN.inc) and at most 3800 MW in 2030 (FKMAX.inc),
*     i.e. the 3 GW plus up to 800 MW overplanting. From 2040 the model may expand freely up to the
*     base data potential (2000 MW RG1 + 4000 MW RG2). The wind is invested, so its cost is in the objective.
*   - Export cables: exactly 1200 MW DK_hub_2-DK2 and 2000 MW DK_hub_2-DE4-E built in 2030 as investments
*     (OFFSHOREGRID_VARLOUPFX.inc), so their cost is in the objective. Only these two cables can be built in
*     2030 (XINVESTSTART = 2030 in model/balopt.opt, every other line closed before 2035 in
*     OFFSHOREGRID_XINVCOST.inc). From 2040 any line, these two included, can be expanded as in BEI_base.
*   - The capability-based CfD itself is a transfer payment and is not modelled. The 3 GW are simply in
*     the same region as any electrolysers, so no separate overplanting region is used.
* The only difference between them:
*   - BEI_MIN: no electrolysers (P2X) on DK_hub_2 (HYDROGEN_AGKN.inc). Everything else as BEI_base.
*   - BEI_P2X: electrolysers on DK_hub_2 allowed as in BEI_base (no HYDROGEN_AGKN.inc in this folder).
* Each file includes the base/data file first and then adds the scenario lines, so later changes
* to the base file are picked up automatically.
* ---------------------------------------------------------------------------------------------
* Variable bounds for the offshore grid add-on, read inside the year loop just before each solve
* (base/addons/_hooks/varloupfx.inc -> base/addons/offshoregrid/bb4/offshoregrid_varloupfx.inc -> this file).
*
* Exactly 3.2 GW of export cables from Bornholm Energy Island, built in 2030:
*   1.2 GW DK_hub_2 - DK2 (Zealand) and 2.0 GW DK_hub_2 - DE4-E (Germany), the planned BEI connections.
* The cables are investments: the investment variable VXKN is fixed (.FX) at these sizes, so the model still pays
* VXKN x XINVCOST (as annuities) in the objective. Fixed capacity (XKFX) would carry no cost, so it is not used.
* (Version 1 of this file set only a lower bound, and the model then built 3.4 + 1.5 GW in 2030.)
* The bounds are only set while 2030 is being solved ($IY411('2030')); afterwards the 2030 investment stays as built.
* From 2040 the model may add cable capacity on any line, these two included, as in BEI_base.

* Stop with a clear message if the cables cannot be invested in (XINVCOST zero or missing for 2030):
ABORT$((NOT IXKN('2030','DK_hub_2','DK2')) OR (NOT IXKN('2030','DK_hub_2','DE4-E'))) "BEI scenario: no 2030 cable investment possible for DK_hub_2-DK2 or DK_hub_2-DE4-E (check XINVCOST and XINVESTSTART)";

VXKN.FX('2030','DK_hub_2','DK2')$IY411('2030')   = 1200;
VXKN.FX('2030','DK2','DK_hub_2')$IY411('2030')   = 1200;
VXKN.FX('2030','DK_hub_2','DE4-E')$IY411('2030') = 2000;
VXKN.FX('2030','DE4-E','DK_hub_2')$IY411('2030') = 2000;
