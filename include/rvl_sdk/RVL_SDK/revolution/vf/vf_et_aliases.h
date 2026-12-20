#ifndef VF_ET_ALIASES_H
#define VF_ET_ALIASES_H
/* Excite Truck symbol-name aliases for RVL_SDK VF donor files */
#define VFipf_vol_set vfManagerBlock
#define VFipf_valid_fn_char lbl_802EEEE0
#define VFipf_toupper vfiToupper
#define VFipf_memset vfMemset
#define VFipf_strcpy strCopyBytes
#define VFipf_strcmp strCmpBytes
#define VFipf_strncmp strNCmpBytes
#define VFipf_w_strncmp strNCmpWide
#define VFiPFCODE_Divide_Width divideWidth
#define VFiPF_GET_LE_U16 fn_800A4C04
#define VFiPFSTR_GetCodeMode getStrPosCode
#define VFiPFSTR_GetStrPos getStrPosForm
#define VFiPFSTR_StrLen VFiPFPATH_GetTokenLength
#define VFiPFENT_LoadShortNameFromBuf VFiPFENT_LoadEntryShortName
#define VFiPFENT_ITER_IteratorInitialize VFiPFENT_ITER_Initialize
#define VFiPFFAT_InitFFD VFiPFENT_InitIterator
#define VFiPFPATH_GetNextCharOfPattern VFiPFPATH_readNextChar
#define VFiPFPATH_cmpNameUni vfPathCmpNameUni
#define VFiPFPATH_cmpTailSFN vfPathCmpTailSFN
#define VFiPFPATH_InitTokenOfPath fn_800B3330
#define VFiPFPATH_SplitPath fn_800B36C4

#define VFiPFCODE_CP932_OEMCharWidth cp932OemCharWidth
#define VFiPFCODE_CP932_UnicodeCharWidth cp932UnicodeCharWidth
#define VFiPFCODE_CP932_isUnicodeMBchar fn_800B72E4
#endif
