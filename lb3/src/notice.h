#ifndef GAME_NOTICE_H_
#define GAME_NOTICE_H_

//сообщения программы пользователю
enum class Notice {
	kControlsFileMissing,
	kControlsBadLine,
	kControlsUnknownAction,
	kControlsKeyRepeated,
	kControlsActionRepeated,
	kControlsActionMissing,
	kStyleFileMissing,
	kStyleBadLine,
	kStyleEntryMissing,
	kLevelsFileInvalid,
	kGameSaved,
	kSaveFailed,
	kGameLoaded,
	kLoadFailed,
	kUnknownKey,
	kInvalidChoice,
	kNoSuchAbility,
	kInventoryEmpty
};

#endif