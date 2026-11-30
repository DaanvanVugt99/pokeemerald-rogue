#ifndef ROGUE_POKEDEX__H
#define ROGUE_POKEDEX__H

#include "global.h"

// New UI/UX for Rogue pokedex
void Rogue_ShowPokedexFromMenu(void);
void Rogue_ShowPokedexFromScript(void);
void Rogue_ShowPokedexFromBattle(void);
void Rogue_ShowPokedexForPartySlot(u8 slot);
void Rogue_SelectPokemonInPokedexFromDex(bool8 requireSeen, bool8 requireCaught);
void Rogue_SelectPokemonInPokedexFromDexVariant(u8 variant, bool8 requireSeen, bool8 requireCaught);
void Rogue_SelectPokemonInSafari();

u8 RoguePokedex_GetDexRegion();
void RoguePokedex_SetDexRegion(u8 region);

u8 RoguePokedex_GetDexVariant();
void RoguePokedex_SetDexVariant(u8 variant);

u8 RoguePokedex_GetDexGenLimit();
u16 RoguePokedex_GetCurrentDexLimit();
u16 RoguePokedex_GetVariantSpeciesAt(u8 variant, u16 index);

bool8 RoguePokedex_IsVariantEditUnlocked();
bool8 RoguePokedex_IsVariantEditEnabled();
bool8 RoguePokedex_IsCuratedVariant(u8 variant);
u16 RoguePokedex_GetNativeGimmickItem(u8 variant);

void RoguePokedex_AppendCuratedOptions(void);
void RoguePokedex_IsSelectedCuratedGroup(void);
void RoguePokedex_AppendSelectedCuratedGroupOptions(void);
void RoguePokedex_AppendGimmickOptions(void);
void RoguePokedex_AppendProfessorOptions(void);
void RoguePokedex_BufferCuratedSelection(void);
void RoguePokedex_GetSelectedNativeGimmick(void);
void RoguePokedex_StoreInitialSelection(void);
void RoguePokedex_GrantInitialGimmickItem(void);
void RoguePokedex_ApplyCuratedSelection(void);
void RoguePokedex_ApplyTrainerPoolForVariant(u8 variant);

bool8 RoguePokedex_IsSpeciesEnabled(u16 species);
bool8 RoguePokedex_IsSpeciesEnabledForDisplay(u16 species);
bool8 RoguePokedex_IsBaseSpeciesEnabled(u16 baseSpecies);
u16 RoguePokedex_GetSpeciesCurrentNum(u16 species);
u16 RoguePokedex_RedirectSpeciesGetSetFlag(u16 species);

u16 RoguePokedex_CountCaughtMonsForVariant(u16 variant, u8 caseID);
u16 RoguePokedex_CountCurrentCaughtMons(u8 caseID);
u16 RoguePokedex_CountNationalCaughtMons(u8 caseID);

bool8 RoguePokedex_IsSpeciesLegendary(u16 species);
bool8 RoguePokedex_IsSpeciesValidBoxLegendary(u16 species);
bool8 RoguePokedex_IsSpeciesValidRoamerLegendary(u16 species);

bool8 RoguePokedex_IsSpeciesParadox(u16 species);

u8 const* RoguePokedex_GetSpeciesName(u16 species);
u8 RoguePokedex_GetSpeciesType(u16 species, u8 typeIndex);
u16 RoguePokedex_GetSpeciesBST(u16 species);
u8 RoguePokedex_GetSpeciesBestStat(u16 species);
u8 RoguePokedex_GetSpeciesWorstStat(u16 species);
void RoguePokedex_GetSpeciesStatArray(u16 species, u8* stats, u8 bufferSize);
u16 RoguePokedex_GetAddedAbilityTutorMove(u16 species, u32 otId);
bool8 RoguePokedex_IsMoveAddition(u16 species, u16 moveIndex, bool8 tutor);
u16 RoguePokedex_GetAbilitySlot(u16 species, u8 slot, u32 otId);
void RoguePokedex_PrintMoveLine(u8 windowId, const u8 *text, u8 row, bool8 added);

#endif
