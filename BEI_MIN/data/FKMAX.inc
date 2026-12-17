* ---------------------------------------------------------------------------------------------
* BEI_MIN scenario (Bornholm Energy Island = offshore hub region DK_hub_2), written 16 Dec 2026 (version 2: 2030 cables fixed at 3.2 GW).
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
$INCLUDE '../../base/data/FKMAX.inc';

* At most 3.8 GW of wind on Bornholm Energy Island (DK_hub_2) in 2030: the 3 GW plus up to 800 MW overplanting
* (Danish Energy Agency: 3 GW, up to 3.8 GW with overplanting). Equation QKMAXFR, same counting as FKMIN.
* No limit is set for 2040 and 2050, so the model may expand up to the wind potential in the base data
* (OFFSHOREGRID_SUBTECHGROUPKPOT.inc: 2000 MW RG1 + 4000 MW RG2 for DK_hub_2).
* To change the overplanting, change 3800 here (nothing else).
FKMAX('2030','DK_hub_2','WIND') = 3800;
