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
$INCLUDE '../../base/data/FKMIN.inc';

* At least 3 GW of wind on Bornholm Energy Island (DK_hub_2) from 2030 on (the CfD-supported 3 GW).
* Equation QKMINFR counts fixed plus invested capacity with fuel WIND in the region (the hub platform has
* fuel DUMMY and does not count). DK_hub_2 has no fixed wind (GKFX), so all of it is invested and costed.
* The model chooses the RG1/RG2 split itself. Setting it for 2040 and 2050 too only stops the capacity from
* falling below 3 GW; it can grow above it.
FKMIN(YYY,'DK_hub_2','WIND')$(YVALUE(YYY) GE 2030) = 3000;
