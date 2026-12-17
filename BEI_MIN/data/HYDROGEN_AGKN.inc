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
$INCLUDE '../../base/data/HYDROGEN_AGKN.inc';

$ifi not %OFFSHOREGRID%==yes $goto BEI_MIN_NO_OFFSHOREGRID
* BEI_MIN: no P2X on Bornholm Energy Island. The hub electrolysers are removed from DK_hub_2. In the base data
* they are only allowed in area DK_hub_2_RG1_2020 (all hydrogen technologies of a hub sit in its RG1_2020 area).
* The H2 tank and the fuel cell stay as in BEI_base, and H2 pipelines through DK_hub_2 can still be built, so
* BEI_MIN and BEI_P2X differ only in the electrolysers. Electrolysers onshore and on the other hubs are unchanged.
AGKN('DK_hub_2_RG1_2020','GNR_ELYS_ELEC_AEC_Y-2020_HUB')=NO;
AGKN('DK_hub_2_RG1_2020','GNR_ELYS_ELEC_AEC_Y-2030_HUB')=NO;
AGKN('DK_hub_2_RG1_2020','GNR_ELYS_ELEC_AEC_Y-2040_HUB')=NO;
AGKN('DK_hub_2_RG1_2020','GNR_ELYS_ELEC_AEC_Y-2050_HUB')=NO;
$label BEI_MIN_NO_OFFSHOREGRID
