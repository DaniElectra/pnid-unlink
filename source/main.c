#include <inttypes.h>
#include <stdio.h>
#include <3ds.h>

Result ACT_GetAccountIndexOfFriendAccountId(u32 *index, u8 friend_account_id) {
	Result ret = 0;
	u32 account_count = 0;

	if (R_FAILED(ret = ACT_GetCommonInfo(&account_count, sizeof(u32), INFO_TYPE_COMMON_NUM_ACCOUNTS))) {
		return ret;
	}

	for (u32 account_index = 1; account_index <= account_count; account_index++) {
		u8 found_friend_account_id = 0;

		if (R_FAILED(ret = ACT_GetAccountInfo(&found_friend_account_id, sizeof(u8), account_index, INFO_TYPE_FP_LOCAL_ACCOUNT_ID))) {
			return ret;
		}

		if (friend_account_id == found_friend_account_id) {
			*index = account_index;
			return 0;
		}
	}

	// Found nothing
	*index = 0;
	return 0;
}

int main(int argc, char* argv[])
{
	gfxInitDefault();
	consoleInit(GFX_TOP, NULL);

	Result ret = 0;
	u32 pnidAccountSlot = 0;
	AccountId pnid = {};

	printf("PNID Unlinker\n");

	if (R_FAILED(ret = actInit(false))) {
		printf("actInit failed with error: %08" PRIX32 "\nPress START to exit\n", ret);
	};

	if (R_SUCCEEDED(ret)) {
		if (R_FAILED(ret = ACT_GetAccountIndexOfFriendAccountId(&pnidAccountSlot, 2))) {
			printf("ACT_GetAccountIndexOfFriendAccountId failed with error: %08" PRIX32 "\nPress START to exit\n", ret);
		}
	}

	if (R_SUCCEEDED(ret)) {
		if (R_FAILED(ret = ACT_GetAccountInfo(pnid, sizeof(pnid), pnidAccountSlot, INFO_TYPE_ACCOUNT_ID))) {
			printf("ACT_GetAccountInfo failed with error: %08" PRIX32 "\nPress START to exit\n", ret);
		}
	}

	if (R_SUCCEEDED(ret)) {
		if (pnid[0] != '\0') {
			printf("Are you sure you want to unlink the following PNID: %s?\nThis will remove the PNID from the console, but won't be deleted from the servers\n\nPress A to confirm, START to exit\n", pnid);
		} else {
			printf("There is no PNID linked on this console\nPress START to exit\n");
		}
	}

	// Main loop
	while (aptMainLoop())
	{
		gspWaitForVBlank();
		gfxSwapBuffers();
		hidScanInput();

		// Your code goes here
		u32 kDown = hidKeysDown();
		if (kDown & KEY_A && pnid[0] != '\0') {
			pnid[0] = '\0';
			if (R_FAILED(ret = ACTA_UnbindServerAccount(pnidAccountSlot, true))) {
				printf("ACTA_UnbindServerAccount failed with error: %08" PRIX32 "\nPress START to exit\n", ret);
			} else {
				printf("PNID unlinked successfully\nPress START to exit\n");
			}
		}

		if (kDown & KEY_START)
			break; // break in order to return to hbmenu
	}

	actExit();
	gfxExit();
	return 0;
}
