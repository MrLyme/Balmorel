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
$INCLUDE '../../base/data/OFFSHOREGRID_XINVCOST.inc';

* XINVESTSTART is 2030 in this scenario (model/balopt.opt), so that the two Bornholm export cables can be
* invested in from 2030. To keep every other line exactly as in BEI_base (where XINVESTSTART = 2035), all other
* investment options before 2035 are closed here (XINVCOST = 0 means no investment). DK_hub_2-DE4-N and the
* hub-to-hub lines open in 2040 as in BEI_base. The 2030 cable sizes are fixed in OFFSHOREGRID_VARLOUPFX.inc.
XINVCOST(YYY,IRRRE,IRRRI)$(XINVCOST(YYY,IRRRE,IRRRI) AND (YYY.VAL LT 2035)
   AND NOT (SAMEAS(IRRRE,'DK_hub_2') AND (SAMEAS(IRRRI,'DK2') OR SAMEAS(IRRRI,'DE4-E')))
   AND NOT (SAMEAS(IRRRI,'DK_hub_2') AND (SAMEAS(IRRRE,'DK2') OR SAMEAS(IRRRE,'DE4-E')))) = 0;
