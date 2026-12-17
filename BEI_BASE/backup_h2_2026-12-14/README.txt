Backup made on 14 Dec 2026 before the supervisor-feedback revision of the BEI_base hydrogen pipeline files.

OFFSHOREGRID_XH2INVCOST.inc  = BEI_base/data/OFFSHOREGRID_XH2INVCOST.inc as it was before the revision
                               (Kountouris et al. 2024 "offshore new" rate for every hub pipeline, 902.13/676.45/450.77
                               per MW per km, no money-year conversion, all 276 active hub pipelines buildable).

BEI_base/data/HYDROGEN_XH2INVCOST.inc did not exist before: BEI_base read base/data/HYDROGEN_XH2INVCOST.inc, which is unchanged.
To undo the revision: copy OFFSHOREGRID_XH2INVCOST.inc back into BEI_base/data and delete BEI_base/data/HYDROGEN_XH2INVCOST.inc.
OFFSHOREGRID_XH2LOSS.inc and OFFSHOREGRID_XH2COST.inc were not changed.
This folder is not read by the model.
