using namespace std;
#include <iostream>
#include <string>
#include <fstream>
#include <random>
#include <chrono>
#include <climits> // added to fix INT_MAX
#include <vector> // added for roullette game to store pocket numbers. -Zane
#include <algorithm> // added for find() function in roulette game. - Zane
#include "raylib.h" // yall will need to install raylib to compile this - Dom
#include <map> // added for card textures in blackjack - Dom
#include <cmath> // added for slots
#include <array> //slots


const int MAX_ACCOUNTS = 5;
const float BASE_WIDTH = 1920.0f;
const float BASE_HEIGHT = 1080.0f;
const Vector2 basicButtonScaleXY = { 50, 50 };

map<string, Texture2D> cardTextures;
map<string, Texture2D> chipTextures;
RenderTexture2D canvas;
Texture2D background;
Vector2 mousePosition;
Font fontInterRegular;
float scale;
float offsetX;
float offsetY;


//handles scaling of any vec2 - Dom
auto scale_transform_vec2 = [&](Vector2 orig) -> Vector2 {
	return Vector2{ (orig.x * scale) + offsetX, (orig.y * scale) + offsetY };
	};

//handles scaling of any rectangle - Dom
auto scale_transform_rect = [&](Rectangle orig) -> Rectangle {
	return Rectangle{ (orig.x * scale) + offsetX,(orig.y * scale) + offsetY,(orig.width * scale), (orig.height * scale), };
	};

struct Account // Account Information
{
	string username;
	string password;
	int balance = 0;
};

struct CasinoAudio
{
	Sound cardPlace = { 0 };
	Sound buttonPress = { 0 };
	Sound raceTrumpets = { 0 };
	Sound horseGalloping = { 0 };
	Sound jackpotWin = { 0 };
	Sound caseOpenSpin = { 0 };
	bool loaded = false;

	void loadAll()
	{
		if (loaded) return;
		cardPlace = LoadSound("assets/Audio/card-place-2.mp3");
		buttonPress = LoadSound("assets/Audio/half-life-button-2.mp3");
		raceTrumpets = LoadSound("assets/Audio/1-horse-race-trumpets.mp3");
		horseGalloping = LoadSound("assets/Audio/horse-galloping-sound.mp3");
		jackpotWin = LoadSound("assets/Audio/win31.mp3");
		caseOpenSpin = LoadSound("assets/Audio/csgo-case-open.mp3");
		loaded = true;

	}

	void unloadAll()
	{
		if (!loaded) return;
		UnloadSound(cardPlace);
		UnloadSound(buttonPress);
		UnloadSound(raceTrumpets);
		UnloadSound(horseGalloping);
		UnloadSound(jackpotWin);
		UnloadSound(caseOpenSpin);
		loaded = false;
	}
};

CasinoAudio casinoAudio;

int balance = 0;
bool playing = true;
bool returnToMenu = false;

void addBalance(int newBalance)
{
	balance += newBalance;
}

class Game
{
private:
	string name;
	int betAmount = 0;
	bool betLocked = false;

public:
	int bet = 0;
	virtual void play() = 0;
	int getBet()
	{
		DrawTexture(background, 0, 0, WHITE);
		displayBet(1100, 100, betAmount, true);
		Rectangle betLockButton = { 800, 600, 150, 50 };
		Rectangle betIncreaseButton = { 800 + ((strlen(to_string(betAmount).c_str()) * 30)), 450, 30, 30 };
		Rectangle betIncrease10Button = { 850 + ((strlen(to_string(betAmount).c_str()) * 30)), 450, 30, 30 };
		Rectangle betIncrease100Button = { 1000 + ((strlen(to_string(betAmount).c_str()) * 30)), 450, 30, 30 };
		Rectangle betIncrease1000Button = { 1200 + ((strlen(to_string(betAmount).c_str()) * 30)), 450, 30, 30 };
		Rectangle betDecreaseButton = { 800 - 25, 450, 30, 30 };
		Rectangle betDecrease10Button = { 800 - 125, 450, 30, 30 };
		Rectangle betDecrease100Button = { 800 - 275, 450, 30, 30 };
		Rectangle betDecrease1000Button = { 800 - 475, 450, 30, 30 };
		Rectangle backButton = { 100, 980, basicButtonScaleXY.x, basicButtonScaleXY.y };
		bool betIncreaseButtonPressed = CheckCollisionPointRec(mousePosition, scale_transform_rect(betIncreaseButton)) && IsMouseButtonPressed(MOUSE_BUTTON_LEFT);
		bool betIncrease10ButtonPressed = CheckCollisionPointRec(mousePosition, scale_transform_rect(betIncrease10Button)) && IsMouseButtonPressed(MOUSE_BUTTON_LEFT);
		bool betIncrease100ButtonPressed = CheckCollisionPointRec(mousePosition, scale_transform_rect(betIncrease100Button)) && IsMouseButtonPressed(MOUSE_BUTTON_LEFT);
		bool betIncrease1000ButtonPressed = CheckCollisionPointRec(mousePosition, scale_transform_rect(betIncrease1000Button)) && IsMouseButtonPressed(MOUSE_BUTTON_LEFT);
		bool betIncreaseButtonUp = CheckCollisionPointRec(mousePosition, scale_transform_rect(betIncreaseButton)) && IsMouseButtonUp(MOUSE_BUTTON_LEFT);
		bool betIncrease10ButtonUp = CheckCollisionPointRec(mousePosition, scale_transform_rect(betIncrease10Button)) && IsMouseButtonUp(MOUSE_BUTTON_LEFT);
		bool betIncrease100ButtonUp = CheckCollisionPointRec(mousePosition, scale_transform_rect(betIncrease100Button)) && IsMouseButtonUp(MOUSE_BUTTON_LEFT);
		bool betIncrease1000ButtonUp = CheckCollisionPointRec(mousePosition, scale_transform_rect(betIncrease1000Button)) && IsMouseButtonUp(MOUSE_BUTTON_LEFT);
		bool betLockButtonPressed = CheckCollisionPointRec(mousePosition, scale_transform_rect(betLockButton)) && IsMouseButtonPressed(MOUSE_BUTTON_LEFT);
		bool betLockButtonUp = CheckCollisionPointRec(mousePosition, scale_transform_rect(betLockButton)) && IsMouseButtonUp(MOUSE_BUTTON_LEFT);
		bool betDecreaseButtonPressed = CheckCollisionPointRec(mousePosition, scale_transform_rect(betDecreaseButton)) && IsMouseButtonPressed(MOUSE_BUTTON_LEFT);
		bool betDecrease10ButtonPressed = CheckCollisionPointRec(mousePosition, scale_transform_rect(betDecrease10Button)) && IsMouseButtonPressed(MOUSE_BUTTON_LEFT);
		bool betDecrease100ButtonPressed = CheckCollisionPointRec(mousePosition, scale_transform_rect(betDecrease100Button)) && IsMouseButtonPressed(MOUSE_BUTTON_LEFT);
		bool betDecrease1000ButtonPressed = CheckCollisionPointRec(mousePosition, scale_transform_rect(betDecrease1000Button)) && IsMouseButtonPressed(MOUSE_BUTTON_LEFT);
		bool betDecreaseButtonUp = CheckCollisionPointRec(mousePosition, scale_transform_rect(betDecreaseButton)) && IsMouseButtonUp(MOUSE_BUTTON_LEFT);
		bool betDecrease10ButtonUp = CheckCollisionPointRec(mousePosition, scale_transform_rect(betDecrease10Button)) && IsMouseButtonUp(MOUSE_BUTTON_LEFT);
		bool betDecrease100ButtonUp = CheckCollisionPointRec(mousePosition, scale_transform_rect(betDecrease100Button)) && IsMouseButtonUp(MOUSE_BUTTON_LEFT);
		bool betDecrease1000ButtonUp = CheckCollisionPointRec(mousePosition, scale_transform_rect(betDecrease1000Button)) && IsMouseButtonUp(MOUSE_BUTTON_LEFT);
		bool backButtonPressed = CheckCollisionPointRec(mousePosition, scale_transform_rect(backButton)) && IsMouseButtonPressed(MOUSE_BUTTON_LEFT);
		bool backButtonUp = CheckCollisionPointRec(mousePosition, scale_transform_rect(backButton)) && IsMouseButtonUp(MOUSE_BUTTON_LEFT);

		DrawTextEx(fontInterRegular, ("Balance: $" + to_string(balance)).c_str(), { 800, 200 }, 30, 2, BLACK);
		DrawTextEx(fontInterRegular, "Select your bet amount:", { 800, 300 }, 30, 2, BLACK);
		DrawTextEx(fontInterRegular, to_string(betAmount).c_str(), { 800, 450 }, 50, 2, BLACK);
		DrawText("+", 800.0f + ((strlen(to_string(betAmount).c_str()) * 30)), 450, 50, WHITE);
		DrawText("+ 10", 850.0f + ((strlen(to_string(betAmount).c_str()) * 30)), 450, 50, WHITE);
		DrawText("+ 100", 1000.0f + ((strlen(to_string(betAmount).c_str()) * 30)), 450, 50, WHITE);
		DrawText("+ 1000", 1200.0f + ((strlen(to_string(betAmount).c_str()) * 30)), 450, 50, WHITE);
		DrawText("-", 800 - 25, 450, 50, WHITE);
		DrawText("- 10", 800 - 125, 450, 50, WHITE);
		DrawText("- 100", 800 - 275, 450, 50, WHITE);
		DrawText("- 1000", 800 - 475, 450, 50, WHITE);
		DrawTextEx(fontInterRegular, "Lock in bet", { 800, 600 }, 30, 2, BLACK);
		DrawRectangleRec(backButton, LIGHTGRAY); // draws the button to exit game - Dom
		DrawTextEx(fontInterRegular, "Back", { backButton.x + backButton.width + 25, (backButton.y + (backButton.height / 3)) }, 30, 2, BLACK);

		if (betIncreaseButtonPressed && betAmount < balance)
		{
			PlaySound(casinoAudio.buttonPress);
			betAmount++;
		}
		if (betIncrease10ButtonPressed && (betAmount+10) < balance)
		{
			PlaySound(casinoAudio.buttonPress);
			betAmount+= 10;
		}
		else if (betIncrease10ButtonPressed)
		{
			PlaySound(casinoAudio.buttonPress);
			betAmount = balance;
		}
		if (betIncrease100ButtonPressed && (betAmount + 100) < balance)
		{
			PlaySound(casinoAudio.buttonPress);	
			betAmount += 100;
		}
		else if (betIncrease100ButtonPressed)
		{
			PlaySound(casinoAudio.buttonPress);
			betAmount = balance;
		}
		if (betIncrease1000ButtonPressed && (betAmount + 1000) < balance)
		{
			PlaySound(casinoAudio.buttonPress);
			betAmount += 1000;
		}
		else if (betIncrease1000ButtonPressed)
		{
			PlaySound(casinoAudio.buttonPress);
			betAmount = balance;
		}
		if (betIncreaseButtonUp)
		{
			DrawText("+", 800.0f + ((strlen(to_string(betAmount).c_str()) * 30)), 450, 50, DARKGRAY);
		}
		if (betIncrease10ButtonUp)
		{
			DrawText("+ 10", 850.0f + ((strlen(to_string(betAmount).c_str()) * 30)), 450, 50, DARKGRAY);
		}
		if (betIncrease100ButtonUp)
		{
			DrawText("+ 100", 1000.0f + ((strlen(to_string(betAmount).c_str()) * 30)), 450, 50, DARKGRAY);
		}
		if (betIncrease1000ButtonUp)
		{
			DrawText("+ 1000", 1200.0f + ((strlen(to_string(betAmount).c_str()) * 30)), 450, 50, DARKGRAY);
		}
		if (betLockButtonPressed && betAmount > 0)
		{
			PlaySound(casinoAudio.buttonPress);
			betLocked = true;
		}
		if (betLockButtonUp)
		{
			DrawTextEx(fontInterRegular, "Lock in bet", { 800, 600 }, 30, 2, DARKGRAY);
		}
		if (betDecreaseButtonPressed && betAmount > 0)
		{
			PlaySound(casinoAudio.buttonPress);
			betAmount--;
		}
		if (betDecrease10ButtonPressed && (betAmount-10) >= 0)
		{
			PlaySound(casinoAudio.buttonPress);
			betAmount-= 10;
		}
		else if (betDecrease10ButtonPressed)
		{
			PlaySound(casinoAudio.buttonPress);
			betAmount = 0;
		}
		if (betDecrease100ButtonPressed && (betAmount-100) >= 0)
		{
			PlaySound(casinoAudio.buttonPress);
			betAmount -= 100;
		}
		else if (betDecrease100ButtonPressed)
		{
			PlaySound(casinoAudio.buttonPress);
			betAmount = 0;
		}
		if (betDecrease1000ButtonPressed && (betAmount-1000) >= 0)
		{
			PlaySound(casinoAudio.buttonPress);
			betAmount -= 1000;
		}
		else if (betDecrease1000ButtonPressed)
		{
			PlaySound(casinoAudio.buttonPress);
			betAmount = 0;
		}
		if (betDecreaseButtonUp)
		{
			DrawText("-", 800 - 25, 450, 50, DARKGRAY);
		}
		if (betDecrease10ButtonUp)
		{
			DrawText("- 10", 800 - 125, 450, 50, DARKGRAY);
		}
		if (betDecrease100ButtonUp)
		{
			DrawText("- 100", 800 - 275, 450, 50, DARKGRAY);
		}
		if (betDecrease1000ButtonUp)
		{
			DrawText("- 1000", 800 - 475, 450, 50, DARKGRAY);
		}
		if (backButtonPressed)
		{
			PlaySound(casinoAudio.buttonPress);
			returnToMenu = true;
			DrawTexture(background, 0, 0, WHITE);

			return -1;
		}
		if (backButtonUp)
		{
			DrawRectangleRec(backButton, DARKGRAY);
		}

		return betLocked ? betAmount : 0;
	}

	void displayBet(double originX, double originY, int betToDisplay, bool displayNumberOfBet)
	{
		int currentDisplayedValue = 0;
		int amountOfChipsToDisplay = 0;
		int xOffset = 0;
		int xOffsetIncrement = 125;
		const int yOffset = 10;
		int yOffset2 = 0;
		if ((betToDisplay - currentDisplayedValue) >= 100000)
		{
			xOffset += xOffsetIncrement;
			if (xOffset > (xOffsetIncrement * 5))
			{
				yOffset2 -= 100;
				xOffset -= (xOffsetIncrement * 5);
			}
			amountOfChipsToDisplay = (betToDisplay - currentDisplayedValue) / 100000;
			for (int i = 0; i < amountOfChipsToDisplay; i++)
			{

				DrawTexture(chipTextures["chip100000"], originX + xOffset, originY - yOffset2 - (i * yOffset), WHITE);
			}
			currentDisplayedValue += amountOfChipsToDisplay * 100000;
		}
		if ((betToDisplay - currentDisplayedValue) >= 25000)
		{
			xOffset += xOffsetIncrement;
			if (xOffset > (xOffsetIncrement*5))
			{
				yOffset2 -= 100;
				xOffset -= (xOffsetIncrement * 5);
			}
			amountOfChipsToDisplay = (betToDisplay - currentDisplayedValue) / 25000;
			for (int i = 0; i < amountOfChipsToDisplay; i++)
			{

				DrawTexture(chipTextures["chip25000"], originX + xOffset, originY - yOffset2 - (i * yOffset), WHITE);
			}
			currentDisplayedValue += amountOfChipsToDisplay * 25000;
		}
		if ((betToDisplay - currentDisplayedValue) >= 5000)
		{
			xOffset += xOffsetIncrement;
			if (xOffset > (xOffsetIncrement * 5))
			{
				yOffset2 -= 100;
				xOffset -= (xOffsetIncrement * 5);
			}
			amountOfChipsToDisplay = (betToDisplay - currentDisplayedValue) / 5000;
			for (int i = 0; i < amountOfChipsToDisplay; i++)
			{
				DrawTexture(chipTextures["chip5000"], originX + xOffset, originY - yOffset2 - (i * yOffset), WHITE);
			}
			currentDisplayedValue += amountOfChipsToDisplay * 5000;
		}
		if ((betToDisplay - currentDisplayedValue) >= 1000)
		{
			xOffset += xOffsetIncrement;
			if (xOffset > (xOffsetIncrement * 5))
			{
				yOffset2 -= 100;
				xOffset -= (xOffsetIncrement * 5);
			}
			amountOfChipsToDisplay = (betToDisplay - currentDisplayedValue) / 1000;
			for (int i = 0; i < amountOfChipsToDisplay; i++)
			{
				DrawTexture(chipTextures["chip1000"], originX + xOffset, originY - yOffset2 - (i * yOffset), WHITE);
			}
			currentDisplayedValue += amountOfChipsToDisplay * 1000;
		}
		if ((betToDisplay - currentDisplayedValue) >= 500)
		{
			xOffset += xOffsetIncrement;
			if (xOffset > (xOffsetIncrement * 5))
			{
				yOffset2 -= 100;
				xOffset -= (xOffsetIncrement * 5);
			}
			amountOfChipsToDisplay = (betToDisplay - currentDisplayedValue) / 500;
			for (int i = 0; i < amountOfChipsToDisplay; i++)
			{
				DrawTexture(chipTextures["chip500"], originX + xOffset, originY - yOffset2 - (i * yOffset), WHITE);
			}
			currentDisplayedValue += amountOfChipsToDisplay * 500;
		}
		if ((betToDisplay - currentDisplayedValue) >= 100)
		{
			xOffset += xOffsetIncrement;
			if (xOffset > (xOffsetIncrement * 5))
			{
				yOffset2 -= 100;
				xOffset -= (xOffsetIncrement * 5);
			}
			amountOfChipsToDisplay = (betToDisplay - currentDisplayedValue) / 100;
			for (int i = 0; i < amountOfChipsToDisplay; i++)
			{
				DrawTexture(chipTextures["chip100"], originX + xOffset, originY - yOffset2 - (i * yOffset), WHITE);
			}
			currentDisplayedValue += amountOfChipsToDisplay * 100;
		}
		if ((betToDisplay - currentDisplayedValue) >= 25)
		{
			xOffset += xOffsetIncrement;
			if (xOffset > (xOffsetIncrement * 5))
			{
				yOffset2 -= 100;
				xOffset -= (xOffsetIncrement * 5);
			}
			amountOfChipsToDisplay = (betToDisplay - currentDisplayedValue) / 25;
			for (int i = 0; i < amountOfChipsToDisplay; i++)
			{
				DrawTexture(chipTextures["chip25"], originX + xOffset, originY - yOffset2 - (i * yOffset), WHITE);
			}
			currentDisplayedValue += amountOfChipsToDisplay * 25;
		}
		if ((betToDisplay - currentDisplayedValue) >= 10)
		{
			xOffset += xOffsetIncrement;
			if (xOffset > (xOffsetIncrement * 5))
			{
				yOffset2 -= 100;
				xOffset -= (xOffsetIncrement * 5);
			}
			amountOfChipsToDisplay = (betToDisplay - currentDisplayedValue) / 10;
			for (int i = 0; i < amountOfChipsToDisplay; i++)
			{
				DrawTexture(chipTextures["chip10"], originX + xOffset, originY - yOffset2 - (i * yOffset), WHITE);
			}
			currentDisplayedValue += amountOfChipsToDisplay * 10;
		}
		if ((betToDisplay - currentDisplayedValue) >= 5)
		{
			xOffset += xOffsetIncrement;
			if (xOffset > (xOffsetIncrement * 5))
			{
				yOffset2 -= 100;
				xOffset -= (xOffsetIncrement * 5);
			}
			amountOfChipsToDisplay = (betToDisplay - currentDisplayedValue) / 5;
			for (int i = 0; i < amountOfChipsToDisplay; i++)
			{
				DrawTexture(chipTextures["chip5"], originX + xOffset, originY - yOffset2 - (i * yOffset), WHITE);
			}
			currentDisplayedValue += amountOfChipsToDisplay * 5;
		}
		if ((betToDisplay - currentDisplayedValue) >= 1)
		{
			xOffset += xOffsetIncrement;
			if (xOffset > (xOffsetIncrement * 5))
			{
				yOffset2 -= 100;
				xOffset -= (xOffsetIncrement * 5);
			}
			amountOfChipsToDisplay = (betToDisplay - currentDisplayedValue) / 1;
			for (int i = 0; i < amountOfChipsToDisplay; i++)
			{
				DrawTexture(chipTextures["chip1"], originX + xOffset, originY - yOffset2 - (i * yOffset), WHITE);
			}
			currentDisplayedValue += amountOfChipsToDisplay * 1;
		}
		if (displayNumberOfBet)
		{
			DrawTextEx(fontInterRegular, ("Bet: $" + to_string(betToDisplay)).c_str(), { float(originX) + 300, float(originY) + 50 }, 30, 2, BLACK);
		}
	}

	void setName(string gameName)
	{
		name = gameName;
	}
	string getName()
	{
		return name;
	}
	void setReturnToMenu(bool value)
	{
		returnToMenu = value;
	}
	bool isBetLocked() const
	{
		return betLocked;
	}
	void resetBetLock() // resets bet lock and amount between roulette number bets - Zane
	{
		betLocked = false;
		betAmount = 0;
	}
};

class Blackjack : public Game
{
private:
	struct card
	{
		string name;
		int value;
		int frequency;
		Texture2D texture;
	};

	int previousBalance = balance;
	bool firstPass = true;
	int dealerHand[11];
	int dealerCount = 0;
	int hand[11];
	int count = 0;
	int hits = 0;
	int currentHandValue = 0;
	int currentDealerHandValue = 0;
	bool playing = false;
	bool doubleDownLock = false;
	bool standing = false;
	default_random_engine generator{ random_device{}() };
	card cards[13] = { {"2", 2, 4}, {"3", 3, 4}, {"4", 4, 4}, {"5", 5, 4}, {"6", 6, 4}, {"7", 7, 4}, {"8", 8, 4}, {"9", 9, 4}, {"10", 10, 4}, {"Jack", 10, 4}, {"Queen", 10, 4}, {"King", 10, 4}, {"Ace", 11, 4} };

	Vector2 lastDisplayedCardPosition = { 400, 300 }; // Starting position for the first card

	bool pickCard(int hand[], int& count)
	{
		if (count >= 11)
		{
			return false;
		}

		int availableCards[13];
		int availableCount = 0;
		for (int i = 0; i < 13; i++)
		{
			if (cards[i].frequency > 0)
			{
				availableCards[availableCount++] = i;
			}
		}

		if (availableCount == 0)
		{
			return false;
		}

		uniform_int_distribution<int> availableDistribution(0, availableCount - 1);
		int drawnIndex = availableCards[availableDistribution(generator)];

		hand[count] = drawnIndex; // Adds card to hand if available
		count++;

		cards[drawnIndex].frequency--; // Removes card from deck
		PlaySound(casinoAudio.cardPlace);
		return true;
	}

	void DisplayDealerHand(const int hand[], int count) // new print function to display dealer hand instead of player (worth noting that its at this point in which a good programmer would refactor all of this dealer vs player stuff into classes using inheritance lmao) - Dom
	{
		float cardScale = 0.35f;
		if (!firstPass && hits>=1)
		{
			for (int i = 0; i < count; i++)
			{
				int cardIndex = hand[i];
				cards[cardIndex].texture = cardTextures[cards[cardIndex].name];
				DrawTextEx(fontInterRegular, "Dealer's Hand", { 50, 350 }, 30, 2, BLACK);
				DrawTextEx(fontInterRegular, ("Value: " + to_string(calculateHandValue(hand, count))).c_str(), { 50, 400 }, 30, 2, BLACK);
				DrawTextureEx(cards[cardIndex].texture, { 400.0f + (i * 100), 300.0f }, 0.0f, cardScale, WHITE);
				lastDisplayedCardPosition = { 400.0f + (i * 100), 300 }; // Update the last displayed card position
			}
		}
		else if (hits<1)
		{
			for (int i = 0; i < count; i++)
			{
				int cardIndex = hand[i];
				cards[cardIndex].texture = cardTextures[cards[cardIndex].name];
				DrawTextEx(fontInterRegular, "Dealer's Hand", { 50, 350 }, 30, 2, BLACK);
				DrawTextEx(fontInterRegular, ("Value: " + to_string(calculateHandValue(hand, count))).c_str(), { 50, 400 }, 30, 2, BLACK);
				DrawTextureEx(cards[cardIndex].texture, { 400.0f + (i * 100), 300.0f }, 0.0f, cardScale, WHITE);
				lastDisplayedCardPosition = { 400.0f + (i * 100), 300 }; // Update the last displayed card position
			}
		}
	}

	void DisplayHand(const int hand[], int count)
	{
		float cardScale = 0.35f;
		for (int i = 0; i < count; i++)
		{
			int cardIndex = hand[i];
			cards[cardIndex].texture = cardTextures[cards[cardIndex].name];
			DrawTextEx(fontInterRegular, "Your Hand", { 50, 650 }, 30, 2, BLACK);
			DrawTextEx(fontInterRegular, ("Value: " + to_string(calculateHandValue(hand, count))).c_str(), { 50, 700 }, 30, 2, BLACK);
			DrawTextureEx(cards[cardIndex].texture, { 400.0f + (i * 100), 600.0f }, 0.0f, cardScale, WHITE);
			lastDisplayedCardPosition = { 400.0f + (i * 100), 600 }; // Update the last displayed card position
		}
	}

	int calculateHandValue(const int hand[], int count)
	{
		int total = 0;
		int aceCount = 0;

		// Sums base values and tracks Aces
		for (int i = 0; i < count; i++)
		{
			int cardIndex = hand[i];
			total += cards[cardIndex].value;
			if (cards[cardIndex].name == "Ace")
			{
				aceCount++;
			}
		}

		// Adjusts Ace values from 11 to 1 if total exceeds 21
		while (total > 21 && aceCount > 0)
		{
			total -= 10;
			aceCount--;
		}

		return total;
	}

	// Win/Lose logic
	auto evaluateHand(int currentHandValue, int currentDealerHandValue, int currentBet, bool standing)
	{
		struct output { bool gameIsOver; string output; };
		if (currentHandValue == 21)
		{
			balance = previousBalance + (currentBet*1.5);
			return output{true, "Blackjack! You won $" + to_string(int(bet * 1.5)) + "!"}; // Round is over
		}
		else if (currentHandValue > 21)
		{
			balance = previousBalance - currentBet;
			return output{true, "You Busted! You lost $" + to_string(int(bet)) + "."}; // Round is over
		}
		else if (currentDealerHandValue > 21)
		{
			balance = previousBalance + currentBet;
			return output{true, "Dealer Busted! You won! $" + to_string(int(bet)) + "!"}; // Round is over
		}
		else if (currentHandValue > currentDealerHandValue && currentDealerHandValue >= 17)
		{
			balance = previousBalance + currentBet;
			return output{true, "You won $" + to_string(int(bet)) + "!" }; // Round is over
		}
		else if (currentHandValue < currentDealerHandValue && currentDealerHandValue >= 17 && standing == true)
		{
			balance = previousBalance - currentBet;
			return output{true, "You lost $" + to_string(int(bet)) + "." }; // Round is over
		}
		else if (currentHandValue == currentDealerHandValue && currentDealerHandValue >= 17 && standing == true)
		{
			return output{true, "Push! No one wins."}; // Round is over
		}
		else
			return output{false, ""}; // Game continues
	}
	void DisplayEndGameScreen(bool gameIsOver, string gameOverText, Rectangle backButton)
	{
		if (gameIsOver)
		{
			DrawTextEx(fontInterRegular, ("Balance: $" + to_string(balance)).c_str(), { 800, 200 }, 30, 2, BLACK);
			bool backButtonPressed = CheckCollisionPointRec(mousePosition, scale_transform_rect(backButton)) && IsMouseButtonPressed(MOUSE_BUTTON_LEFT);
			bool backButtonUp = CheckCollisionPointRec(mousePosition, scale_transform_rect(backButton)) && IsMouseButtonUp(MOUSE_BUTTON_LEFT);
			DrawTextEx(fontInterRegular, gameOverText.c_str(), {800, 520}, 50, 2, BLACK);
			DrawRectangleRec(backButton, LIGHTGRAY); // draws the button to exit game - Dom
			DrawTextEx(fontInterRegular, "End Round", { backButton.x + backButton.width + 25, (backButton.y + (backButton.height / 3)) }, 30, 2, BLACK);

			if (backButtonPressed)
			{
				returnToMenu = true;
				DrawTexture(background, 0, 0, WHITE);
				return;
			}
			if (backButtonUp)
			{
				DrawRectangleRec(backButton, DARKGRAY);
			}
		}
	}


public:
	void play() override
	{
		setName("Blackjack");

		Rectangle forfeitButton = { 100, 980, basicButtonScaleXY.x, basicButtonScaleXY.y };
		Rectangle hitButton = { 800, 980, basicButtonScaleXY.x, basicButtonScaleXY.y };
		Rectangle standButton = { 1000, 980, basicButtonScaleXY.x, basicButtonScaleXY.y };
		Rectangle doubleDownButton = { 1200, 980, basicButtonScaleXY.x, basicButtonScaleXY.y };
		Rectangle backFromEndButton = { 100, 980, basicButtonScaleXY.x, basicButtonScaleXY.y };

		bool forfeitButtonPressed = CheckCollisionPointRec(mousePosition, scale_transform_rect(forfeitButton)) && IsMouseButtonPressed(MOUSE_BUTTON_LEFT);
		bool forfeitButtonUp = CheckCollisionPointRec(mousePosition, scale_transform_rect(forfeitButton)) && IsMouseButtonUp(MOUSE_BUTTON_LEFT);
		bool hitButtonPressed = CheckCollisionPointRec(mousePosition, scale_transform_rect(hitButton)) && IsMouseButtonPressed(MOUSE_BUTTON_LEFT);
		bool hitButtonUp = CheckCollisionPointRec(mousePosition, scale_transform_rect(hitButton)) && IsMouseButtonUp(MOUSE_BUTTON_LEFT);
		bool standButtonPressed = CheckCollisionPointRec(mousePosition, scale_transform_rect(standButton)) && IsMouseButtonPressed(MOUSE_BUTTON_LEFT);
		bool standButtonUp = CheckCollisionPointRec(mousePosition, scale_transform_rect(standButton)) && IsMouseButtonUp(MOUSE_BUTTON_LEFT);
		bool doubleDownButtonPressed = CheckCollisionPointRec(mousePosition, scale_transform_rect(doubleDownButton)) && IsMouseButtonPressed(MOUSE_BUTTON_LEFT);
		bool doubleDownButtonUp = CheckCollisionPointRec(mousePosition, scale_transform_rect(doubleDownButton)) && IsMouseButtonUp(MOUSE_BUTTON_LEFT);


		if (!isBetLocked())
		{
			bet = getBet();
			if (bet == -1 || bet == 0)
			{
				return;
			}
		}

		DrawTexture(background, 0, 0, WHITE);
		if (!evaluateHand(currentHandValue, currentDealerHandValue, bet, standing).gameIsOver)
		{
			if (standing && currentDealerHandValue <17)
			{
				pickCard(dealerHand, dealerCount); // picks second and all following dealer cards after player stands ( the second dealer card is no longer drawn at the real life time anymore we just pretend it is :( ) - Dom
			}
			if (hits + 2 > count && !standing && currentHandValue <=32)
			{
				pickCard(hand, count);
			}
		}

		DrawTextEx(fontInterRegular, getName().c_str(), { 800, 100 }, 50, 2, BLACK);
		DisplayHand(hand, count); // refactored the print hand function to display hand using raylib textures instead of console output. - Dom
		DisplayDealerHand(dealerHand, dealerCount); // refactored the print dealer hand function to display dealer hand using raylib textures instead of console output. - Dom
		if (!evaluateHand(currentHandValue, currentDealerHandValue, bet, standing).gameIsOver)
		{
			DrawTextEx(fontInterRegular, ("Balance: $" + to_string(balance)).c_str(), { 800, 200 }, 30, 2, BLACK);
			displayBet(1100, 100, bet, true);

			if (firstPass)
			{
				pickCard(dealerHand, dealerCount); // draws initial dealer card with new variables to store dealer hand seperatley - Dom
			}


			if (!standing)
			{
				DrawTextureEx(cardTextures["back"], { lastDisplayedCardPosition.x + 100, lastDisplayedCardPosition.y }, 0.0f, 0.35f, WHITE); // displays the second dealer card face down - Dom
			}

			DrawRectangleRec(forfeitButton, LIGHTGRAY); // draws the button to exit game - Dom
			DrawTextEx(fontInterRegular, "Forfeit and give up bet", { forfeitButton.x + forfeitButton.width + 25, (forfeitButton.y + (forfeitButton.height / 3)) }, 30, 2, BLACK);
			DrawRectangleRec(hitButton, LIGHTGRAY);
			DrawTextEx(fontInterRegular, "Hit", { hitButton.x + hitButton.width + 25, (hitButton.y + (hitButton.height / 3)) }, 30, 2, BLACK);
			DrawRectangleRec(standButton, LIGHTGRAY);
			DrawTextEx(fontInterRegular, "Stand", { standButton.x + standButton.width + 25, (standButton.y + (standButton.height / 3)) }, 30, 2, BLACK);
			if (hits < 1)
			{
				DrawRectangleRec(doubleDownButton, LIGHTGRAY);
				DrawTextEx(fontInterRegular, "Double Down", { doubleDownButton.x + doubleDownButton.width + 25, (doubleDownButton.y + (doubleDownButton.height / 3)) }, 30, 2, BLACK);
			}


			if (forfeitButtonPressed)
			{
				PlaySound(casinoAudio.buttonPress);
				if (isBetLocked() && bet >= 0)
				{
					balance -= bet;
					playing = false;
				}
				setReturnToMenu(true);
				return;
			}
			if (forfeitButtonUp)
			{
				DrawRectangleRec(forfeitButton, DARKGRAY);
			}

			if (hitButtonPressed)
			{
				PlaySound(casinoAudio.buttonPress);
				if (isBetLocked() && bet >= 0)
				{
					bool stand;
					stand = false;
					hits++;

				}
			}
			if (hitButtonUp)
			{
				DrawRectangleRec(hitButton, DARKGRAY);
			}
			if (standButtonPressed)
			{
				PlaySound(casinoAudio.buttonPress);
				if (isBetLocked() && bet >= 0)
				{
					bool stand;
					stand = true;
					standing = true;
				}
			}
			if (standButtonUp)
			{
				DrawRectangleRec(standButton, DARKGRAY);
			}
			if (doubleDownButtonPressed && hits<1)
			{
				PlaySound(casinoAudio.buttonPress);
				// picks last card manually then stands - Dom
				bet *= 2;
				pickCard(hand, count);
				standing = true;
			}
			if (doubleDownButtonUp)
			{
				DrawRectangleRec(doubleDownButton, DARKGRAY);
			}
		}

		currentDealerHandValue = calculateHandValue(dealerHand, dealerCount);
		currentHandValue = calculateHandValue(hand, count);

		DisplayEndGameScreen(evaluateHand(currentHandValue, currentDealerHandValue, bet, standing).gameIsOver, evaluateHand(currentHandValue, currentDealerHandValue, bet, standing).output, backFromEndButton);

		firstPass = false;
	}
};
class Slots : public Game
{
private:
	enum SlotState { READY_TO_SPIN, SPINNING, ROUND_OVER };
	static const int SYMBOL_COUNT = 10; // Values 0 through 9

	SlotState state = READY_TO_SPIN;
	std::array<int, 3> reels = { 7, 7, 7 };
	std::array<float, 3> reelTimers = { 0.0f, 0.0f, 0.0f };
	std::array<float, 3> reelScrollOffsets = { 0.0f, 0.0f, 0.0f };
	std::array<bool, 3> reelActive = { false, false, false };

	std::array<Texture2D, SYMBOL_COUNT> symbolTextures{};
	bool texturesLoaded = false;

	float leverAngle = 0.0f;
	float winFlashTimer = 0.0f;
	bool lastSpinWon = false;
	bool isFreeRespin = false;
	string resultText = "";
	string bonusSubText = "";

	default_random_engine generator{ random_device{}() };
	uniform_int_distribution<int> symbolDist{ 0, SYMBOL_COUNT - 1 };

	string getSymbolName(int val)
	{
		switch (val)
		{
		case 0: return "Cherry (0)";
		case 1: return "Lemon (1)";
		case 2: return "Orange (2)";
		case 3: return "Plum (3)";
		case 4: return "Watermelon (4)";
		case 5: return "Grapes (5)";
		case 6: return "Horseshoe (6)";
		case 7: return "Lucky 7";
		case 8: return "Bell (8)";
		case 9: return "Diamond (9)";
		default: return "Symbol";
		}
	}

	void initTextures()
	{
		if (texturesLoaded) return;
		{

		symbolTextures.at(0) = LoadTexture("assets/PixelJackpotItems/Scaled_x4/Slot_Symbols/Cherries.png");
		symbolTextures.at(1) = LoadTexture("assets/PixelJackpotItems/Scaled_x4/Slot_Symbols/Lemon.png");
		symbolTextures.at(2) = LoadTexture("assets/PixelJackpotItems/Scaled_x4/Slot_Symbols/Orange.png");
		symbolTextures.at(3) = LoadTexture("assets/PixelJackpotItems/Scaled_x4/Slot_Symbols/Plum.png");
		symbolTextures.at(4) = LoadTexture("assets/PixelJackpotItems/Scaled_x4/Slot_Symbols/Watermelon.png");
		symbolTextures.at(5) = LoadTexture("assets/PixelJackpotItems/Scaled_x4/Slot_Symbols/Grapes.png");
		symbolTextures.at(6) = LoadTexture("assets/PixelJackpotItems/Scaled_x4/Lucky_Charms/Horseshoe.png");
		symbolTextures.at(7) = LoadTexture("assets/PixelJackpotItems/Scaled_x4/Slot_Symbols/LuckySeven.png");
		symbolTextures.at(8) = LoadTexture("assets/PixelJackpotItems/Scaled_x4/Slot_Symbols/Bell.png");
		symbolTextures.at(9) = LoadTexture("assets/PixelJackpotItems/Scaled_x4/Lucky_Charms/Diamond.png");

		for (int i = 0; i < SYMBOL_COUNT; i++)
		{
			SetTextureFilter(symbolTextures.at(i), TEXTURE_FILTER_POINT);
		}

		texturesLoaded = true;

		}
	}

	void resetSlotMachine()
	{
		StopSound(casinoAudio.caseOpenSpin);
		state = READY_TO_SPIN;
		leverAngle = 0.0f;
		winFlashTimer = 0.0f;
		lastSpinWon = false;
		isFreeRespin = false;
		resultText = "";
		bonusSubText = "";
		for (int i = 0; i < 3; i++)
		{
			reelTimers.at(i) = 0.0f;
			reelScrollOffsets.at(i) = 0.0f;
			reelActive.at(i) = false;
		}
	}

	void startSpin()
	{
		if (bet > 0 && balance >= bet)
		{
			balance -= bet;
			state = SPINNING;
			leverAngle = 65.0f;
			lastSpinWon = false;
			isFreeRespin = false;
			resultText = "";
			bonusSubText = "";

			StopSound(casinoAudio.caseOpenSpin);
			PlaySound(casinoAudio.caseOpenSpin);

			for (int i = 0; i < 3; i++)
			{
				reelActive.at(i) = true;
				reelTimers.at(i) = 1.0f + (i * 0.55f);
				reels.at(i) = symbolDist(generator);
			}
		}
	}

	// Evaluates all 8 rules from your original paytable
	void evaluateSpinResults()
	{
		int r0 = reels.at(0);
		int r1 = reels.at(1);
		int r2 = reels.at(2);

		// Rule 8 Check: Exactly Two 7s -> Free Respin on the 3rd Reel!
		int sevenCount = (r0 == 7 ? 1 : 0) + (r1 == 7 ? 1 : 0) + (r2 == 7 ? 1 : 0);
		if (sevenCount == 2 && !isFreeRespin)
		{
			// Move the two 7s into slots 0 & 1 and respin the 3rd reel for free!
			reels.at(0) = 7;
			reels.at(1) = 7;
			reels.at(2) = symbolDist(generator);
			reelActive.at(2) = true;
			reelTimers.at(2) = 1.2f;
			isFreeRespin = true;
			bonusSubText = "TWO 7s! FREE RESPIN ON REEL 3!";
			return; // Stay in SPINNING state while reel 3 respins
		}

		StopSound(casinoAudio.caseOpenSpin);

		int totalWinnings = 0;
		bool allThreeMatch = (r0 == r1 && r1 == r2);
		bool anyTwoMatch = (r0 == r1 || r1 == r2 || r0 == r2);
		bool isStraightRun = ((r1 == r0 + 1 && r2 == r1 + 1) || (r1 == r0 - 1 && r2 == r1 - 1));
		int sum = r0 + r1 + r2;
		bool hitJackpot = false;

		// Primary Line Payouts (Highest wins)
		if (allThreeMatch && r0 == 7)
		{
			totalWinnings = bet * 15;
			hitJackpot = true;
			resultText = "MEGA JACKPOT! [7][7][7] -> 15x Bet ($" + to_string(totalWinnings) + ")!";
		}
		else if (allThreeMatch && (r0 == 9 || r0 == 0))
		{
			totalWinnings = bet * 8;
			hitJackpot = true;
			resultText = "MINI JACKPOT! Triple " + getSymbolName(r0) + " -> 8x Bet ($" + to_string(totalWinnings) + ")!";
		}
		else if (allThreeMatch)
		{
			totalWinnings = bet * 4;
			resultText = "TRIPLE MATCH! Three " + getSymbolName(r0) + "s -> 4x Bet ($" + to_string(totalWinnings) + ")!";
		}
		else if (isStraightRun)
		{
			totalWinnings = bet * 3;
			resultText = "STRAIGHT RUN (" + to_string(r0) + "-" + to_string(r1) + "-" + to_string(r2) + ") -> 3x Bet ($" + to_string(totalWinnings) + ")!";
		}
		else if (anyTwoMatch)
		{
			totalWinnings = (int)(bet * 1.5f);
			resultText = "PAIR MATCH! Any 2 Match -> 1.5x Bet ($" + to_string(totalWinnings) + ")!";
		}

		// Rule 7: Sum Equals 21 -> Lucky 21 Bonus (+2x Bet)
		if (sum == 21)
		{
			int luckyBonus = bet * 2;
			totalWinnings += luckyBonus;
			if (resultText.empty())
			{
				resultText = "LUCKY 21 BONUS! (" + to_string(r0) + "+" + to_string(r1) + "+" + to_string(r2) + "=21) -> +2x Bet ($" + to_string(totalWinnings) + ")!";
			}
			else
			{
				bonusSubText = "+ LUCKY 21 BONUS! Total Won: $" + to_string(totalWinnings) + "!";
			}
		}

		if (totalWinnings > 0)
		{
			balance += totalWinnings;
			lastSpinWon = true;
			winFlashTimer = 2.5f;
			if (hitJackpot)
			{
				PlaySound(casinoAudio.jackpotWin);
			}
		}
		else
		{
			lastSpinWon = false;
			resultText = "No match (" + to_string(r0) + " - " + to_string(r1) + " - " + to_string(r2) + "). Better luck next spin!";
		}

		isFreeRespin = false;
		state = ROUND_OVER;
	}

	void DrawReel(int index, float x, float y, float width, float height)
	{
		Rectangle reelBox = { x, y, width, height };
		DrawRectangleRec(reelBox, RAYWHITE);

		BeginScissorMode((int)x, (int)y, (int)width, (int)height);

		if (reelActive.at(index))
		{
			int baseIdx = (int)(reelScrollOffsets.at(index) / height);
			float subOffset = fmodf(reelScrollOffsets.at(index), height);

			for (int row = -1; row <= 1; row++)
			{
				int symIdx = abs(baseIdx + row + index * 3) % SYMBOL_COUNT;
				Texture2D tex = symbolTextures.at(symIdx);

				float drawX = x + (width - tex.width) / 2.0f;
				float drawY = y + (height - tex.height) / 2.0f + (row * height) + subOffset;
				DrawTexture(tex, (int)drawX, (int)drawY, WHITE);
			}
		}
		else
		{
			Texture2D tex = symbolTextures.at(reels.at(index));
			float drawX = x + (width - tex.width) / 2.0f;
			float drawY = y + (height - tex.height) / 2.0f;
			DrawTexture(tex, (int)drawX, (int)drawY, WHITE);
		}

		DrawLineEx({ x, y + height / 2.0f }, { x + width, y + height / 2.0f }, 3, Fade(RED, 0.35f));
		EndScissorMode();

		Color borderColor = (lastSpinWon && ((int)(winFlashTimer * 8) % 2 == 0)) ? YELLOW : GOLD;
		DrawRectangleLinesEx(reelBox, 5, borderColor);
	}

	void DrawPaytablePanel()
	{
		Rectangle panel = { 40, 260, 470, 560 };
		DrawRectangleRounded(panel, 0.06f, 10, { 25, 20, 25, 235 });
		DrawRectangleRoundedLinesEx(panel, 0.06f, 10, 4, GOLD);

		DrawTextEx(fontInterRegular, "SLOTS PAYTABLE", { 125, 280 }, 30, 2, GOLD);
		DrawLineEx({ 65, 322 }, { 485, 322 }, 2, GOLD);

		DrawTextEx(fontInterRegular, "[7][7][7]  ->  15x Bet", { 65, 345 }, 22, 1, GOLD);
		DrawTextEx(fontInterRegular, "[9][9][9]  ->  8x Bet", { 65, 395 }, 22, 1, SKYBLUE);
		DrawTextEx(fontInterRegular, "[0][0][0]  ->  8x Bet", { 65, 445 }, 22, 1, PINK);
		DrawTextEx(fontInterRegular, "Any 3 Match -> 4x Bet", { 65, 495 }, 22, 1, RAYWHITE);
		DrawTextEx(fontInterRegular, "Straight Run -> 3x Bet", { 65, 545 }, 22, 1, RAYWHITE);
		DrawTextEx(fontInterRegular, "Any 2 Match -> 1.5x Bet", { 65, 595 }, 22, 1, LIGHTGRAY);
		DrawTextEx(fontInterRegular, "Sum = 21 -> +2x Bonus", { 65, 645 }, 22, 1, GREEN);
		DrawTextEx(fontInterRegular, "Two 7s -> Free 3rd Respin", { 65, 695 }, 22, 1, YELLOW);
	}

	void DrawSlotMachine(Rectangle& leverHitbox)
	{
		DrawPaytablePanel();

		Rectangle cabinet = { 560, 260, 740, 560 };
		DrawRectangleRounded(cabinet, 0.03f, 12, { 155, 25, 35, 255 });
		DrawRectangleRoundedLinesEx(cabinet, 0.03f, 12, 8, GOLD);

		Rectangle marquee = { 610, 290, 640, 80 };
		DrawRectangleRounded(marquee, 0.8f, 8, { 30, 15, 20, 255 });
		DrawRectangleRoundedLinesEx(marquee, 0.8f, 8, 4, GOLD);
		DrawTextEx(fontInterRegular, "LUCKY 777 SLOTS", { 715, 310 }, 42, 2, GOLD);

		float startX = 620.0f;
		float reelY = 410.0f;
		float reelWidth = 190.0f;
		float reelHeight = 230.0f;
		float spacing = 25.0f;

		for (int i = 0; i < 3; i++)
		{
			DrawReel(i, startX + i * (reelWidth + spacing), reelY, reelWidth, reelHeight);
		}

		// Live Sum & Status Plate inside cabinet
		int currentSum = reels.at(0) + reels.at(1) + reels.at(2);
		Rectangle infoPlate = { 610, 680, 640, 95 };
		DrawRectangleRounded(infoPlate, 0.15f, 8, BLACK);
		DrawRectangleRoundedLinesEx(infoPlate, 0.15f, 8, 3, GOLD);
		DrawTextEx(fontInterRegular, "0=CHERRY   7=LUCKY 7   9=DIAMOND", { 655, 695 }, 23, 2, GOLD);

		string sumDisplay = reelActive.at(0) || reelActive.at(1) || reelActive.at(2)
			? "ROLLING..."
			: ("REEL SUM: " + to_string(currentSum) + (currentSum == 21 ? " (LUCKY 21!)" : ""));
		DrawTextEx(fontInterRegular, sumDisplay.c_str(), { 765, 735 }, 24, 2, currentSum == 21 ? GREEN : RAYWHITE);

		// Side Pull-Lever
		DrawRectangle(1300, 490, 35, 80, DARKGRAY);
		float rad = leverAngle * DEG2RAD;
		Vector2 pivot = { 1320, 530 };
		Vector2 knobPos = { pivot.x + 55.0f + sinf(rad) * 45.0f, pivot.y - 180.0f + cosf(rad) * 180.0f };

		DrawLineEx(pivot, knobPos, 14, LIGHTGRAY);
		DrawCircleV(knobPos, 32, RED);
		DrawCircleV({ knobPos.x - 8, knobPos.y - 8 }, 9, PINK);

		leverHitbox = { knobPos.x - 35, knobPos.y - 35, 70, 70 };
	}

public:
	~Slots()
	{
		if (texturesLoaded)
		{
			for (int i = 0; i < SYMBOL_COUNT; i++)
			{
				UnloadTexture(symbolTextures.at(i));
			}
		}
	}

	void play() override
	{
		setName("Slots");

		DrawTexture(background, 0, 0, WHITE);
		DrawTextEx(fontInterRegular, getName().c_str(), { 800, 100 }, 50, 2, BLACK);
		DrawTextEx(fontInterRegular, ("Balance: $" + to_string(balance) + "   |   Bet: $" + to_string(bet)).c_str(), { 800, 200 }, 30, 2, BLACK);

		if (!isBetLocked())
		{
			bet = getBet();
			if (bet == -1 || bet == 0)
			{
				return;
			}
		}

		initTextures();

		Rectangle exitButton = { 100, 980, basicButtonScaleXY.x, basicButtonScaleXY.y };
		Rectangle spinButton = { 800, 980, basicButtonScaleXY.x, basicButtonScaleXY.y };

		float dt = GetFrameTime();

		Rectangle leverHitbox = { 1340, 315, 70, 70 };
		DrawSlotMachine(leverHitbox);

		bool exitHover = CheckCollisionPointRec(mousePosition, scale_transform_rect(exitButton));
		bool exitPressed = exitHover && IsMouseButtonPressed(MOUSE_BUTTON_LEFT);

		bool spinHover = CheckCollisionPointRec(mousePosition, scale_transform_rect(spinButton));
		bool spinPressed = spinHover && IsMouseButtonPressed(MOUSE_BUTTON_LEFT);
		bool leverPressed = CheckCollisionPointRec(mousePosition, scale_transform_rect(leverHitbox)) && IsMouseButtonPressed(MOUSE_BUTTON_LEFT);

		if (state == READY_TO_SPIN)
		{
			if (leverAngle > 0.0f)
			{
				leverAngle = fmaxf(0.0f, leverAngle - 180.0f * dt);
			}

			DrawRectangleRec(exitButton, exitHover ? DARKGRAY : LIGHTGRAY);
			DrawTextEx(fontInterRegular, "Exit to Menu", { exitButton.x + exitButton.width + 25, exitButton.y + (exitButton.height / 3) }, 30, 2, BLACK);

			if (balance >= bet)
			{
				DrawRectangleRec(spinButton, spinHover ? DARKGRAY : LIGHTGRAY);
				DrawTextEx(fontInterRegular, "Spin Reels", { spinButton.x + spinButton.width + 25, spinButton.y + (spinButton.height / 3) }, 30, 2, BLACK);

				if (spinPressed || leverPressed || IsKeyPressed(KEY_SPACE))
				{
					PlaySound(casinoAudio.buttonPress);
					startSpin();
				}
			}
			else
			{
				DrawTextEx(fontInterRegular, "Insufficient balance to spin!", { 730, 880 }, 34, 2, RED);
			}

			if (exitPressed)
			{
				PlaySound(casinoAudio.buttonPress);
				resetSlotMachine();
				setReturnToMenu(true);
				return;
			}
		}
		else if (state == SPINNING)
		{
			const char* spinStatus = isFreeRespin ? bonusSubText.c_str() : "Spinning...";
			DrawTextEx(fontInterRegular, spinStatus, { 750, 880 }, 34, 2, isFreeRespin ? YELLOW : BLACK);

			bool anyStillSpinning = false;
			for (int i = 0; i < 3; i++)
			{
				if (reelActive.at(i))
				{
					anyStillSpinning = true;
					reelTimers.at(i) -= dt;
					reelScrollOffsets.at(i) += 1800.0f * dt;

					if (reelTimers.at(i) <= 0.0f)
					{
						reelActive.at(i) = false;
						reelScrollOffsets.at(i) = 0.0f;
					}
				}
			}

			if (!anyStillSpinning)
			{
				evaluateSpinResults();
			}
		}
		else if (state == ROUND_OVER)
		{
			if (winFlashTimer > 0.0f)
			{
				winFlashTimer -= dt;
			}

			if (leverAngle > 0.0f)
			{
				leverAngle = fmaxf(0.0f, leverAngle - 180.0f * dt);
			}

			Color msgColor = lastSpinWon ? YELLOW : BLACK;
			DrawTextEx(fontInterRegular, resultText.c_str(), { 560, 855 }, 34, 2, msgColor);

			if (!bonusSubText.empty())
			{
				DrawTextEx(fontInterRegular, bonusSubText.c_str(), { 640, 905 }, 32, 2, YELLOW);
			}

			DrawRectangleRec(exitButton, exitHover ? DARKGRAY : LIGHTGRAY);
			DrawTextEx(fontInterRegular, "Exit to Menu", { exitButton.x + exitButton.width + 25, exitButton.y + (exitButton.height / 3) }, 30, 2, BLACK);

			if (balance >= bet)
			{
				DrawRectangleRec(spinButton, spinHover ? DARKGRAY : LIGHTGRAY);
				DrawTextEx(fontInterRegular, "Spin Again", { spinButton.x + spinButton.width + 25, spinButton.y + (spinButton.height / 3) }, 30, 2, BLACK);

				if (spinPressed || leverPressed || IsKeyPressed(KEY_SPACE))
				{
					startSpin();
				}
			}
			else
			{
				DrawTextEx(fontInterRegular, "Out of funds! Exit to Menu.", { 800, 990 }, 30, 2, RED);
			}

			if (exitPressed)
			{
				PlaySound(casinoAudio.buttonPress);
				resetSlotMachine();
				returnToMenu = true;
				setReturnToMenu(true);
				return;
			}
		}
	}
};








class Roulette : public Game // Recycled code from previous project of mine, and from Slots + Blackjack. -Zane
{

private:
	struct PocketGroup // holds color name and associated pocket numbers
	{
		string colorName;
		vector<int> pocketNumbers;
	};

	int choice = 1; // 1=Red, 2=Black, 3=Even, 4=Odd, 5=Number 
	int betQuantity = 1; // number of number bets from 1 to 3 
	int specificNumberBet = 0; // chosen pocket number 0-36 
	int selectedNumbers[3] = { 0, 0, 0 }; // stores up to 3 chosen numbers 
	int wagerAmounts[3] = { 0, 0, 0 }; // stores wager for each number bet 
	int betsPlaced = 0; // total number bets locked in 
	bool standardBetPlaced = false; // tracks if choice 1-4 bet is placed - Zane
	bool placingBet = false; // true while getBet() is active - Zane
	bool spinning = false; // true while wheel spin animation is playing - Zane
	bool spun = false; // tracks if the wheel has spun 
	string resultText = ""; // displays winning pocket and outcome 

	// Sprite sheet settings: 1 row of 24 frames, cropped slightly to prevent neighboring wheel bleed
	Texture2D spinSheet = { 0 };
	bool spinTextureLoaded = false;
	int sheetColumns = 30;
	int sheetRows = 1;
	int totalSpinFrames = 30;
	int currentSpinFrame = 0;
	float frameWidth = 0.0f;
	float frameHeight = 0.0f;
	float animTimer = 0.0f;
	float frameDuration = 1.0f / 30.0f; // 1 frame every 1/30th of a second
	float spinTimeRemaining = 0.0f;
	float totalSpinDuration = 2.2f;

	void loadSpinTexture()
	{
		if (spinTextureLoaded) return;
		spinSheet = LoadTexture("assets/roulette-spin-Sheet.png");
		if (spinSheet.id != 0)
		{
			int cols = std::max(1, sheetColumns);
			int rows = std::max(1, sheetRows);
			frameWidth = static_cast<float>(spinSheet.width) / static_cast<float>(cols);
			frameHeight = static_cast<float>(spinSheet.height) / static_cast<float>(rows);
			spinTextureLoaded = true;
		}
	}

	void resolveSpin()
	{
		default_random_engine generator(random_device{}()); // random generator for wheel - Zane
		uniform_int_distribution<int> wheelDistribution(0, 36); // wheel pockets 0-36 - Zane
		int winningPocket = wheelDistribution(generator); // picks winning pocket - Zane

		PocketGroup blackGroup = { "Black", {2, 4, 6, 8, 10, 11, 13, 15, 17, 20, 22, 24, 26, 28, 29, 31, 33, 35} };
		PocketGroup redGroup = { "Red", {1, 3, 5, 7, 9, 12, 14, 16, 18, 19, 21, 23, 25, 27, 30, 32, 34, 36} };
		PocketGroup greenGroup = { "Green", {0} };

		vector<PocketGroup> allPocketGroups = { blackGroup, redGroup, greenGroup }; // Groups all pocket groups into a vector for easier access - Zane
		vector<int> targetNumbers = { winningPocket }; // holds the winning pocket number for comparison - Zane

		string winningColor = "";
		for (int target : targetNumbers)
		{
			for (const auto& group : allPocketGroups) // searches through each pocket group to find the winning color - Zane
			{
				if (find(group.pocketNumbers.begin(), group.pocketNumbers.end(), target) != group.pocketNumbers.end())
				{
					winningColor = group.colorName;
				}
			}
		}

		bool isEven = false;
		if (winningPocket == 0) // checks if the winning pocket is 0 - Zane
		{
			// Zero is neither even nor odd
		}
		else if (winningPocket % 2 == 0) // check for even logic - Zane
		{
			isEven = true;
		}
		else // check for odd logic - Zane
		{
			isEven = false;
		}

		bool won = false;
		int totalPayout = 0;

		// evaluates win and payout for choice 1-4 or choice 5 - Zane
		if (choice == 1 && winningColor == "Red")
		{
			won = true;
		}
		else if (choice == 2 && winningColor == "Black")
		{
			won = true;
		}
		else if (choice == 3 && winningPocket != 0 && isEven)
		{
			won = true;
		}
		else if (choice == 4 && winningPocket != 0 && !isEven)
		{
			won = true;
		}
		else if (choice == 5)
		{
			for (int i = 0; i < betsPlaced; i++)
			{
				if (winningPocket == selectedNumbers[i])
				{
					won = true;
					int payout = wagerAmounts[i] * 36; // 35:1 profit plus original wager - Zane
					balance += payout;
					totalPayout += payout;
				}
			}
		}

		if (won)
		{
			if (choice != 5)
			{
				int winnings = bet * 2; // 2x payout for outside/even/odd bets - Zane
				balance += winnings;
				totalPayout = winnings;
			}
			resultText = "Pocket " + to_string(winningPocket) + " (" + winningColor + ") - Won $" + to_string(totalPayout);
		}
		else
		{
			resultText = "Pocket " + to_string(winningPocket) + " (" + winningColor + ") - You lost your bet.";
		}
	}

public:

	void play() override
	{
		setName("Roulette");

		loadSpinTexture();

		float dt = GetFrameTime();

		// defines buttons for bet type, quantity, number, place bet, spin, and back - Zane
		Rectangle choiceButton = { 800, 280, 520, 45 };
		Rectangle qtyDownButton = { 800, 340, 45, 45 };
		Rectangle qtyUpButton = { 955, 340, 45, 45 };
		Rectangle numDec10Button = { 740, 400, 55, 45 };
		Rectangle numDec1Button = { 805, 400, 45, 45 };
		Rectangle numInc1Button = { 945, 400, 45, 45 };
		Rectangle numInc10Button = { 1000, 400, 55, 45 };
		Rectangle placeBetButton = { 800, 470, 260, 45 };
		Rectangle spinButton = { 800, 620, 220, 50 };
		Rectangle backButton = { 100, 980, basicButtonScaleXY.x, basicButtonScaleXY.y };

		// checks button clicks and releases - Zane
		bool choicePressed = CheckCollisionPointRec(mousePosition, scale_transform_rect(choiceButton)) && IsMouseButtonPressed(MOUSE_BUTTON_LEFT);
		bool qtyDownPressed = CheckCollisionPointRec(mousePosition, scale_transform_rect(qtyDownButton)) && IsMouseButtonPressed(MOUSE_BUTTON_LEFT);
		bool qtyUpPressed = CheckCollisionPointRec(mousePosition, scale_transform_rect(qtyUpButton)) && IsMouseButtonPressed(MOUSE_BUTTON_LEFT);
		bool numDec10Pressed = CheckCollisionPointRec(mousePosition, scale_transform_rect(numDec10Button)) && IsMouseButtonPressed(MOUSE_BUTTON_LEFT);
		bool numDec1Pressed = CheckCollisionPointRec(mousePosition, scale_transform_rect(numDec1Button)) && IsMouseButtonPressed(MOUSE_BUTTON_LEFT);
		bool numInc1Pressed = CheckCollisionPointRec(mousePosition, scale_transform_rect(numInc1Button)) && IsMouseButtonPressed(MOUSE_BUTTON_LEFT);
		bool numInc10Pressed = CheckCollisionPointRec(mousePosition, scale_transform_rect(numInc10Button)) && IsMouseButtonPressed(MOUSE_BUTTON_LEFT);
		bool placeBetPressed = CheckCollisionPointRec(mousePosition, scale_transform_rect(placeBetButton)) && IsMouseButtonPressed(MOUSE_BUTTON_LEFT);
		bool spinPressed = CheckCollisionPointRec(mousePosition, scale_transform_rect(spinButton)) && IsMouseButtonPressed(MOUSE_BUTTON_LEFT);
		bool spinUp = CheckCollisionPointRec(mousePosition, scale_transform_rect(spinButton)) && IsMouseButtonUp(MOUSE_BUTTON_LEFT);
		bool backPressed = CheckCollisionPointRec(mousePosition, scale_transform_rect(backButton)) && IsMouseButtonPressed(MOUSE_BUTTON_LEFT);
		bool backUp = CheckCollisionPointRec(mousePosition, scale_transform_rect(backButton)) && IsMouseButtonUp(MOUSE_BUTTON_LEFT);

		// opens getBet() only after clicking Place Bet for choice 1-4 - Zane
		if (choice != 5 && placingBet && !standardBetPlaced)
		{
			int enteredBet = getBet();
			if (enteredBet == -1)
			{
				placingBet = false;
				return;
			}
			if (isBetLocked() && enteredBet > 0)
			{
				bet = enteredBet;
				balance -= bet; // deducts bet for choice 1-4 - Zane
				standardBetPlaced = true;
				placingBet = false;
			}
			else
			{
				return;
			}
		}

		// opens getBet() for each number bet slot after clicking Place Bet - Zane
		if (choice == 5 && placingBet && betsPlaced < betQuantity)
		{
			int enteredBet = getBet();
			if (enteredBet == -1)
			{
				placingBet = false;
				return;
			}
			if (isBetLocked() && enteredBet > 0)
			{
				selectedNumbers[betsPlaced] = specificNumberBet;
				wagerAmounts[betsPlaced] = enteredBet;
				balance -= enteredBet; // deducts wager for this number bet - Zane
				betsPlaced++;
				specificNumberBet = 0;
				placingBet = false;
				resetBetLock(); // resets lock so the next button click opens getBet() fresh - Zane
			}
			else
			{
				return;
			}
		}

		DrawTexture(background, 0, 0, WHITE); // draws background image - Zane
		DrawTextEx(fontInterRegular, getName().c_str(), { 800, 100 }, 50, 2, BLACK); // draws title - Zane
		DrawTextEx(fontInterRegular, ("Balance: $" + to_string(balance)).c_str(), { 800, 200 }, 30, 2, BLACK); // draws balance - Zane

		if (choicePressed && !spinning && !spun && !placingBet && !standardBetPlaced && betsPlaced == 0)
		{
			PlaySound(casinoAudio.buttonPress);
			choice = (choice % 5) + 1; // cycles bet choice 1 to 5 - Zane
		}

		if (choice != 5 && !spinning && !spun && !placingBet && !standardBetPlaced)
		{
			if (placeBetPressed && balance > 0)
			{
				PlaySound(casinoAudio.buttonPress);
				resetBetLock();
				placingBet = true; // enters bet screen for choice 1-4 - Zane
				return;
			}
		}

		if (choice == 5 && !spinning && !spun && !placingBet)
		{
			if (qtyDownPressed && betQuantity > 1 && betsPlaced < betQuantity - 1)
			{
				PlaySound(casinoAudio.buttonPress);
				betQuantity--; // decreases bet quantity (min 1) - Zane
			}
			if (qtyUpPressed && betQuantity < 3)
			{
				PlaySound(casinoAudio.buttonPress);
				betQuantity++; // increases bet quantity (max 3) - Zane
			}
			if (numDec10Pressed)
			{
				PlaySound(casinoAudio.buttonPress);
				specificNumberBet = (specificNumberBet - 10 >= 0) ? specificNumberBet - 10 : 0; // decreases number by 10 - Zane
			}
			if (numDec1Pressed && specificNumberBet > 0)
			{
				PlaySound(casinoAudio.buttonPress);
				specificNumberBet--; // decreases number by 1 - Zane
			}
			if (numInc1Pressed && specificNumberBet < 36)
			{
				PlaySound(casinoAudio.buttonPress);
				specificNumberBet++; // increases number by 1 - Zane
			}
			if (numInc10Pressed)
			{
				PlaySound(casinoAudio.buttonPress);
				specificNumberBet = (specificNumberBet + 10 <= 36) ? specificNumberBet + 10 : 36; // increases number by 10 - Zane
			}

			// starts getBet() for the next number bet when clicked - Zane
			if (placeBetPressed && betsPlaced < betQuantity && balance > 0)
			{
				PlaySound(casinoAudio.buttonPress);
				resetBetLock();
				placingBet = true; // enters bet screen for current number bet
				return;
			}
		}

		bool readyToSpin = (choice >= 1 && choice <= 4 && isBetLocked()) || (choice == 5 && betsPlaced == betQuantity && betsPlaced > 0);

		if (spinPressed && !spinning && !spun && readyToSpin)
		{
			PlaySound(casinoAudio.buttonPress);
			spinning = true;
			spinTimeRemaining = totalSpinDuration;
			currentSpinFrame = 0;
			animTimer = 0.0f;
			resultText = "";
			StopSound(casinoAudio.caseOpenSpin);
			PlaySound(casinoAudio.caseOpenSpin);
		}

		// Update wheel spin animation before revealing win/lose text
		if (spinning)
		{
			int maxFrames = std::max(1, std::min(totalSpinFrames, std::max(1, sheetColumns) * std::max(1, sheetRows)));
			spinTimeRemaining -= dt;
			animTimer += dt;
			if (animTimer >= frameDuration)
			{
				animTimer -= frameDuration;
				currentSpinFrame = (currentSpinFrame + 1) % maxFrames;
			}

			if (spinTimeRemaining <= 0.0f)
			{
				spinning = false;
				spun = true;
				resolveSpin(); // Calculates winning pocket and sets resultText ONLY after animation finishes
			}
		}

		// Draw roulette-spin-Sheet.png
		if (spinTextureLoaded && frameWidth > 0.0f && frameHeight > 0.0f)
		{
			int cols = std::max(1, sheetColumns);
			int frameToDraw = spinning ? currentSpinFrame : 0;
			int col = frameToDraw % cols;
			int row = frameToDraw / cols;

			Rectangle src = {
				col * frameWidth,
				row * frameHeight,
				frameWidth,
				frameHeight
			};

			float wheelScale = 1.0f;
			Rectangle dest = {
				220.0f,
				260.0f,
				frameWidth * wheelScale,
				frameHeight * wheelScale
			};

			DrawTexturePro(spinSheet, src, dest, { 0.0f, 0.0f }, 0.0f, WHITE);
		}

		// builds choice label text - Zane
		string choiceLabel = "Choice: ";
		if (choice == 1) choiceLabel += "1. Red (2x)";
		else if (choice == 2) choiceLabel += "2. Black (2x)";
		else if (choice == 3) choiceLabel += "3. Even (2x)";
		else if (choice == 4) choiceLabel += "4. Odd (2x)";
		else choiceLabel += "5. Number 0-36 (35:1 + wager)";

		// draws choice button - Zane
		DrawRectangleRec(choiceButton, LIGHTGRAY);
		DrawTextEx(fontInterRegular, choiceLabel.c_str(), { choiceButton.x + 15, choiceButton.y + 10 }, 24, 2, BLACK);
		
		// draws place bet button for choices 1-4 - Zan
		if (choice != 5)
		{
			string label = standardBetPlaced ? ("Bet Placed: $" + to_string(bet)) : "Place Bet";
			DrawRectangleRec(placeBetButton, LIGHTGRAY);
			DrawTextEx(fontInterRegular, label.c_str(), { placeBetButton.x + 12, placeBetButton.y + 10 }, 22, 2, BLACK);
		}

		// draws choice 5 controls and placed bets - Zane
		if (choice == 5)
		{
			DrawRectangleRec(qtyDownButton, LIGHTGRAY);
			DrawTextEx(fontInterRegular, "-", { qtyDownButton.x + 14, qtyDownButton.y + 8 }, 30, 2, BLACK);
			DrawTextEx(fontInterRegular, ("Qty: " + to_string(betQuantity) + "/3").c_str(), { 855, 348 }, 24, 2, BLACK);
			DrawRectangleRec(qtyUpButton, LIGHTGRAY);
			DrawTextEx(fontInterRegular, "+", { qtyUpButton.x + 14, qtyUpButton.y + 8 }, 30, 2, BLACK);

			DrawRectangleRec(numDec10Button, LIGHTGRAY);
			DrawTextEx(fontInterRegular, "-10", { numDec10Button.x + 8, numDec10Button.y + 10 }, 22, 2, BLACK);
			DrawRectangleRec(numDec1Button, LIGHTGRAY);
			DrawTextEx(fontInterRegular, "-", { numDec1Button.x + 14, numDec1Button.y + 8 }, 30, 2, BLACK);
			DrawTextEx(fontInterRegular, ("#" + to_string(specificNumberBet)).c_str(), { 862, 408 }, 26, 2, BLACK);
			DrawRectangleRec(numInc1Button, LIGHTGRAY);
			DrawTextEx(fontInterRegular, "+", { numInc1Button.x + 14, numInc1Button.y + 8 }, 30, 2, BLACK);
			DrawRectangleRec(numInc10Button, LIGHTGRAY);
			DrawTextEx(fontInterRegular, "+10", { numInc10Button.x + 8, numInc10Button.y + 10 }, 22, 2, BLACK);

			DrawRectangleRec(placeBetButton, LIGHTGRAY);
			DrawTextEx(fontInterRegular, ("Place Bet (" + to_string(betsPlaced) + "/" + to_string(betQuantity) + ")").c_str(), { placeBetButton.x + 12, placeBetButton.y + 10 }, 22, 2, BLACK);

			for (int i = 0; i < betsPlaced; i++)
			{
				string betLine = "Bet " + to_string(i + 1) + ": #" + to_string(selectedNumbers[i]) + " ($" + to_string(wagerAmounts[i]) + ")";
				DrawTextEx(fontInterRegular, betLine.c_str(), { 800, 525.0f + (i * 25) }, 20, 2, BLACK);
			}
		}

		// draws spin button and result text - Zane
		DrawRectangleRec(spinButton, LIGHTGRAY);
		DrawTextEx(fontInterRegular, spinning ? "Spinning..." : "Spin Wheel", { spinButton.x + 15, spinButton.y + 10 }, 28, 2, BLACK);
		if (spinUp & !spinning)
		{
			DrawRectangleRec(spinButton, DARKGRAY);
		}

		// Only display win/lose result text once spinning finishes
		if (spun && !spinning)
		{
			StopSound(casinoAudio.caseOpenSpin);
			DrawTextEx(fontInterRegular, resultText.c_str(), { 800, 690 }, 28, 2, BLACK);
		}

		DrawTextEx(fontInterRegular, resultText.c_str(), { 800, 690 }, 28, 2, BLACK);

		// draws back button - Zane
		DrawRectangleRec(backButton, LIGHTGRAY);
		DrawTextEx(fontInterRegular, "Back", { backButton.x + backButton.width + 25, backButton.y + (backButton.height / 3) }, 30, 2, BLACK);
		if (backUp)
		{
			DrawRectangleRec(backButton, DARKGRAY);
		}

		if (backPressed)
		{
			PlaySound(casinoAudio.buttonPress);
			StopSound(casinoAudio.caseOpenSpin);
			setReturnToMenu(true);
		}

		/*bool keepPlaying = true;
		while (keepPlaying)
		{
			if (balance <= 0)
			{
				cout << "Insufficient balance to play Roulette. Returning to main menu.\n";
				break;
			}

			cout << "Roulette selected. \n";
			bet = getBet();
			balance -= bet;

			int choice = 0;
			int specificNumberBet = -1; // To store the chosen number if applicable
			cout << "\nChoose your bet type:\n";
			cout << "1. Red (Pays 2x)\n";
			cout << "2. Black (Pays 2x)\n";
			cout << "3. Even (Pays 2x)\n";
			cout << "4. Odd (Pays 2x)\n";
			cout << "5. Specific Number (0-36) (Pays 35x)\n";
			cout << "Choice: ";
			cin >> choice;

			if (choice == 5)
			{
				cout << "Enter a number to bet on (0-36): ";
				cin >> specificNumberBet;
				if (specificNumberBet < 0 || specificNumberBet > 36)
				{
					cout << "Invalid number. Returning your bet and exiting to menu.\n";
					balance += bet;
					break;
				}
			}
			else if (choice < 1 || choice > 4)
			{
				cout << "Invalid choice. Returning your bet and exiting to menu.\n";
				balance += bet;
				break;
			}

			default_random_engine generator(random_device{}());
			uniform_int_distribution<int> wheelDistribution(0, 36);
			int winningPocket = wheelDistribution(generator);

			cout << "\nThe roulette wheel spins...\n";
			cout << "Winning Number: " << winningPocket << endl;

			PocketGroup blackGroup = { "Black", {2, 4, 6, 8, 10, 11, 13, 15, 17, 20, 22, 24, 26, 28, 29, 31, 33, 35} };
			PocketGroup redGroup = { "Red", {1, 3, 5, 7, 9, 12, 14, 16, 18, 19, 21, 23, 25, 27, 30, 32, 34, 36} };
			PocketGroup greenGroup = { "Green", {0} };

			vector<PocketGroup> allPocketGroups = { blackGroup, redGroup, greenGroup }; // Groups all pocket groups into a vector for easier access
			vector<int> targetNumbers = { winningPocket }; // holds the winning pocket number for comparison

			string winningColor = "";
			for (int target : targetNumbers)
			{
				for (const auto& group : allPocketGroups) // searches through each pocket group to find the winning color
				{
					if (find(group.pocketNumbers.begin(), group.pocketNumbers.end(), target) != group.pocketNumbers.end())
					{
						winningColor = group.colorName;
						cout << group.colorName << endl;
					}
				}
			}

			bool isEven = false;
			if (winningPocket == 0) // checks if the winning pocket is 0
			{
				// Zero is neither even nor odd
			}
			else if (winningPocket % 2 == 0) // check for even logic
			{
				cout << "Even" << endl;
				isEven = true;
			}
			else // check for odd logic
			{
				cout << "Odd" << endl;
				isEven = false;
			}

			bool won = false;
			if (choice == 1 && winningColor == "Red")
			{
				won = true;
			}
			else if (choice == 2 && winningColor == "Black")
			{
				won = true;
			}
			else if (choice == 3 && winningPocket != 0 && isEven)
			{
				won = true;
			}
			else if (choice == 4 && winningPocket != 0 && !isEven)
			{
				won = true;
			}
			else if (choice == 5 && winningPocket == specificNumberBet)
			{
				won = true;
				int payoutMultiplier = 35;
			}

			if (won)
			{
				int winnings = bet * 2;
				balance += winnings;
				cout << "You won! Payout: +" << winnings << "\n";
			}
			else
			{
				cout << "You lost your bet.\n";
			}

			cout << "Current Balance: " << balance << "\n\n";

			int gameChoice = 0;
			cout << "Choose an option:\n1. Play Again\n2. Exit to Casino Menu\nChoice: ";
			cin >> gameChoice;

			if (gameChoice == 2)
			{
				keepPlaying = false;
			}
		}*/
	}
};

class HorseRace : public Game
{
	enum class RacePhase
	{
		SELECT_AREA,
		PICK_HORSE,
		PLACE_BET,
		RACING,
		FINISHED
	};

	struct RaceHorse
	{
		int number = 1;
		float x = 0.0f;
		float y = 0.0f;
		double distance = 0.0;
		float animTimer = 0.0f;
		int currentFrame = 0;
		bool finished = false;
		int place = 0;
		Color tint = WHITE;
	};

	RacePhase phase = RacePhase::SELECT_AREA;
	int horseCount = 0;
	double finishDistance = 100.0;
	int selectedHorseIndex = -1; // 0 to horseCount - 1
	int finishedCount = 0;
	int lockedBet = 0;
	int lastPayout = 0;
	bool betDeducted = false;
	bool trumpetsPlaying = false;
	bool gallopingStarted = false;

	Texture2D horseSheet = { 0 };
	bool sheetLoaded = false;
	int frameCount = 6; // Adjust if Horse-Run.png has a different number of horizontal frames
	float frameWidth = 0.0f;
	float frameHeight = 0.0f;
	float frameDuration = 0.09f;

	std::vector<RaceHorse> racers;
	std::default_random_engine rng{ std::random_device{}() };

	void loadHorseSheet()
	{
		if (sheetLoaded) return;
		horseSheet = LoadTexture("assets/ErzaAssetHorse/Horse-Run.png");
		if (horseSheet.id != 0)
		{
			frameHeight = static_cast<float>(horseSheet.height);
			frameWidth = (frameCount > 0) ? (static_cast<float>(horseSheet.width) / static_cast<float>(frameCount)) : frameHeight;
			sheetLoaded = true;
		}
	}

	void initRacers(int count, double targetDist)
	{
		horseCount = count;
		finishDistance = targetDist;
		selectedHorseIndex = -1;
		finishedCount = 0;
		lockedBet = 0;
		lastPayout = 0;
		betDeducted = false;

		racers.clear();
		racers.resize(count);

		float trackTop = 240.0f;
		float trackHeight = 640.0f;
		float laneHeight = trackHeight / static_cast<float>(count);
		float spriteHeight = (frameHeight > 0.0f) ? frameHeight : 64.0f;

		Color laneTints[10] = {
			WHITE, SKYBLUE, GOLD, MAGENTA, LIME,
			VIOLET, ORANGE, PINK, BEIGE, MAROON
		};

		for (int i = 0; i < count; i++)
		{
			racers[i].number = i + 1;
			racers[i].x = 220.0f;
			racers[i].y = trackTop + (laneHeight * i) + ((laneHeight - spriteHeight) * 0.5f);
			racers[i].distance = 0.0;
			racers[i].animTimer = static_cast<float>(i) * 0.03f;
			racers[i].currentFrame = i % std::max(1, frameCount);
			racers[i].finished = false;
			racers[i].place = 0;
			racers[i].tint = laneTints[i % 10];
		}
	}

	double getMultiplier(int count, int place) const
	{
		if (count == 3)
		{
			if (place == 1) return 2.0;
		}
		else if (count == 5)
		{
			if (place == 1) return 3.0;
			if (place == 2) return 2.0;
			if (place == 3) return 1.5;
		}
		else if (count == 7)
		{
			if (place == 1) return 4.0;
			if (place == 2) return 3.0;
			if (place == 3) return 2.0;
			if (place == 4) return 1.5;
		}
		else if (count == 10)
		{
			if (place == 1) return 5.0;
			if (place == 2) return 4.0;
			if (place == 3) return 3.0;
			if (place == 4) return 2.0;
			if (place == 5) return 1.5;
		}
		return 0.0;
	}

	void stopRaceSounds()
	{
		StopSound(casinoAudio.raceTrumpets);
		StopSound(casinoAudio.horseGalloping);
		trumpetsPlaying = false;
		gallopingStarted = false;
	}

	void startRaceAudio()
	{
		stopRaceSounds();
		PlaySound(casinoAudio.raceTrumpets);
		trumpetsPlaying = true;
		gallopingStarted = false;
	}

	void resetAll()
	{
		stopRaceSounds();
		resetBetLock();
		phase = RacePhase::SELECT_AREA;
		horseCount = 0;
		finishDistance = 100.0;
		selectedHorseIndex = -1;
		finishedCount = 0;
		lockedBet = 0;
		lastPayout = 0;
		betDeducted = false;
		racers.clear();
	}

public:
	~HorseRace()
	{
		stopRaceSounds();
		if (sheetLoaded && horseSheet.id != 0)
		{
			UnloadTexture(horseSheet);
			horseSheet = { 0 };
			sheetLoaded = false;
		}
	}

	void play() override
	{
		setName("Horse Race");
		loadHorseSheet();

		float dt = GetFrameTime();
		Rectangle backButton = { 100, 980, basicButtonScaleXY.x, basicButtonScaleXY.y };
		bool backPressed = CheckCollisionPointRec(mousePosition, scale_transform_rect(backButton)) && IsMouseButtonPressed(MOUSE_BUTTON_LEFT);
		bool backUp = CheckCollisionPointRec(mousePosition, scale_transform_rect(backButton)) && IsMouseButtonUp(MOUSE_BUTTON_LEFT);

		// Insures bets happens AFTER area and horse are chosen
		if (phase == RacePhase::PLACE_BET)
		{
			int entered = getBet();
			if (entered == -1)
			{
				resetAll();
				setReturnToMenu(true);
				return;
			}
			if (isBetLocked() && entered > 0)
			{
				bet = entered;
				lockedBet = entered;
				if (!betDeducted)
				{
					balance -= lockedBet;
					betDeducted = true;
				}
				phase = RacePhase::RACING;
				startRaceAudio();
				return;
			}
			return;
		}

		DrawTexture(background, 0, 0, WHITE);
		DrawTextEx(fontInterRegular, getName().c_str(), { 800, 80 }, 50, 2, BLACK);
		DrawTextEx(fontInterRegular, ("Balance: $" + to_string(balance)).c_str(), { 800, 145 }, 30, 2, BLACK);

		// Prompts user to select racing area (3, 5, 7, or 10 horses)
		if (phase == RacePhase::SELECT_AREA)
		{
			DrawTextEx(fontInterRegular, "Select a Racing Area:", { 250, 240 }, 36, 2, BLACK);

			Rectangle areaButtons[4] = {
				{ 250, 320, 520, 60 },
				{ 250, 405, 520, 60 },
				{ 250, 490, 520, 60 },
				{ 250, 575, 520, 60 }
			};
			const char* areaLabels[4] = {
				"1. Small Area (3 Horses)",
				"2. Medium Area (5 Horses)",
				"3. Large Area (7 Horses)",
				"4. Extra Large Area (10 Horses)"
			};
			int counts[4] = { 3, 5, 7, 10 };
			double dists[4] = { 100.0, 200.0, 350.0, 500.0 };

			for (int i = 0; i < 4; i++)
			{
				bool hover = CheckCollisionPointRec(mousePosition, scale_transform_rect(areaButtons[i]));
				DrawRectangleRec(areaButtons[i], hover ? DARKGRAY : LIGHTGRAY);
				DrawTextEx(fontInterRegular, areaLabels[i], { areaButtons[i].x + 20, areaButtons[i].y + 15 }, 28, 2, BLACK);

				if (hover && IsMouseButtonPressed(MOUSE_BUTTON_LEFT))
				{
					PlaySound(casinoAudio.buttonPress);
					initRacers(counts[i], dists[i]);
					phase = RacePhase::PICK_HORSE;
					break;
				}
			}
		}
		// Displays the exact # of horses in the area and pick one to be betted on
		else if (phase == RacePhase::PICK_HORSE)
		{
			DrawTextEx(fontInterRegular,
				("Area Horses (" + to_string(horseCount) + ") - Pick a horse to bet on:").c_str(),
				{ 220, 220 }, 34, 2, BLACK);

			for (int i = 0; i < horseCount; i++)
			{
				Rectangle pickBtn = { 250.0f, 285.0f + (i * 62.0f), 420.0f, 52.0f };
				bool hover = CheckCollisionPointRec(mousePosition, scale_transform_rect(pickBtn));

				DrawRectangleRec(pickBtn, hover ? DARKGRAY : LIGHTGRAY);
				DrawTextEx(fontInterRegular,
					("Horse #" + to_string(racers[i].number)).c_str(),
					{ pickBtn.x + 20.0f, pickBtn.y + 12.0f }, 28, 2, BLACK);

				if (hover && IsMouseButtonPressed(MOUSE_BUTTON_LEFT))
				{
					PlaySound(casinoAudio.buttonPress);
					selectedHorseIndex = i;
					resetBetLock();
					phase = RacePhase::PLACE_BET;
					break;
				}
			}
		}
		// Makes horses run across the screen using RNG pacing
		else if (phase == RacePhase::RACING)
		{
			if (trumpetsPlaying && !IsSoundPlaying(casinoAudio.raceTrumpets))
			{
				trumpetsPlaying = false;
				gallopingStarted = true;
				PlaySound(casinoAudio.horseGalloping);
			}

			float trackStartX = 220.0f;
			float trackEndX = 1580.0f;
			float trackSpan = trackEndX - trackStartX;

			DrawTextEx(fontInterRegular,
				("Backing Horse #" + to_string(selectedHorseIndex + 1) + " | Bet: $" + to_string(lockedBet)).c_str(),
				{ 220, 190 }, 28, 2, BLACK);

			// Finish line
			DrawLineEx({ trackEndX, 230.0f }, { trackEndX, 900.0f }, 5.0f, RED);
			DrawTextEx(fontInterRegular, "FINISH", { trackEndX - 45.0f, 195.0f }, 24, 2, RED);

			std::uniform_int_distribution<int> chanceDist(0, 99);

			for (int i = 0; i < horseCount; i++)
			{
				RaceHorse& h = racers[i];

				if (!h.finished)
				{
					// RNG step rate scaled by dt so movement stays smooth across diff fps's
					int roll = chanceDist(rng);
					double stepRate = 0.0;
					if (roll < 50)      stepRate = 18.0;
					else if (roll < 80) stepRate = 32.0;
					else if (roll < 95) stepRate = 55.0;
					else                stepRate = 95.0;

					h.distance += stepRate * static_cast<double>(dt);

					// Advances running animation frames
					h.animTimer += dt;
					if (h.animTimer >= frameDuration)
					{
						h.animTimer -= frameDuration;
						h.currentFrame = (h.currentFrame + 1) % std::max(1, frameCount);
					}

					if (h.distance >= finishDistance)
					{
						h.distance = finishDistance;
						h.finished = true;
						finishedCount++;
						h.place = finishedCount;
					}
				}

				float progress = static_cast<float>(std::min(1.0, h.distance / finishDistance));
				h.x = trackStartX + (progress * trackSpan);

				DrawTextEx(fontInterRegular,
					("#" + to_string(h.number)).c_str(),
					{ 140.0f, h.y + 12.0f }, 24, 1,
					(i == selectedHorseIndex) ? WHITE : BLACK);

				if (sheetLoaded && frameWidth > 0.0f && frameHeight > 0.0f)
				{
					Rectangle src = {
						h.currentFrame * frameWidth,
						0.0f,
						frameWidth,
						frameHeight
					};
					DrawTextureRec(horseSheet, src, { h.x, h.y }, h.tint);
				}
				else
				{
					DrawCircleV({ h.x + 24.0f, h.y + 24.0f }, 20.0f, h.tint);
				}
			}

			if (finishedCount >= horseCount)
			{
				stopRaceSounds();
				int playerPlace = racers[selectedHorseIndex].place;
				double mult = getMultiplier(horseCount, playerPlace);
				if (mult > 0.0)
				{
					lastPayout = static_cast<int>(lockedBet * mult);
					balance += lastPayout;
				}
				else
				{
					lastPayout = 0;
				}
				phase = RacePhase::FINISHED;
			}
		}
		// Show the placements of horses, payout, and replay or back controls
		else if (phase == RacePhase::FINISHED)
		{
			int playerPlace = racers[selectedHorseIndex].place;
			DrawTextEx(fontInterRegular,
				("Your Horse #" + to_string(selectedHorseIndex + 1) + " finished #" + to_string(playerPlace) + "!").c_str(),
				{ 250, 240 }, 34, 2, BLACK);

			if (lastPayout > 0)
			{
				DrawTextEx(fontInterRegular,
					("You Won $" + to_string(lastPayout) + "!").c_str(),
					{ 250, 290 }, 34, 2, RAYWHITE);
			}
			else
			{
				DrawTextEx(fontInterRegular,
					("You Lost $" + to_string(lockedBet) + ".").c_str(),
					{ 250, 290 }, 34, 2, RED);
			}

			for (int p = 1; p <= horseCount; p++)
			{
				for (int i = 0; i < horseCount; i++)
				{
					if (racers[i].place == p)
					{
						DrawTextEx(fontInterRegular,
							(to_string(p) + ". Horse #" + to_string(racers[i].number)).c_str(),
							{ 250.0f, 350.0f + ((p - 1) * 34.0f) }, 26, 2, BLACK);
					}
				}
			}

			Rectangle againBtn = { 800, 500, 320, 55 };
			bool againHover = CheckCollisionPointRec(mousePosition, scale_transform_rect(againBtn));
			DrawRectangleRec(againBtn, againHover ? DARKGRAY : LIGHTGRAY);
			DrawTextEx(fontInterRegular, "Race Again", { againBtn.x + 25, againBtn.y + 12 }, 28, 2, BLACK);

			if (againHover && IsMouseButtonPressed(MOUSE_BUTTON_LEFT))
			{
				PlaySound(casinoAudio.buttonPress);
				resetAll();
			}
		}

		// Back button
		DrawRectangleRec(backButton, LIGHTGRAY);
		DrawTextEx(fontInterRegular, "Back", { backButton.x + backButton.width + 25, (backButton.y + (backButton.height / 3)) }, 30, 2, BLACK);
		if (backUp)
		{
			DrawRectangleRec(backButton, DARKGRAY);
		}
		if (backPressed)
		{
			PlaySound(casinoAudio.buttonPress);
			resetAll();
			setReturnToMenu(true);
		}
	}
};
		/*while (true)
		{
			if (balance <= 0) {
				cout << "You do not have enough balance to play." << endl;
				break;
			}

			cout << "==========================" << endl;
			cout << "    Horse Race selected" << endl;
			cout << "==========================" << endl;

			cout << "\n Choose an area: " << endl;

			if (cin.fail())
			{
				cout << "Invalid input. Please enter a number.\n";

				cin.clear();
				cin.ignore(INT_MAX, '\n');

				continue;
			}

			cout << "1.Small Area			(3  horses)" << endl;
			cout << "2.Medium Area			(5  horses)" << endl;
			cout << "3.Large Area			(7  horses)" << endl;
			cout << "4.Extra Large Area		(10 horses)" << endl;
			cout << "5.Back" << endl;

			int choice;
			cout << "\nChoice: " << endl;
			cin >> choice;

			switch (choice)
			{
			case 1:
				playRace(balance, 3, 100);
				break;

			case 2:
				playRace(balance, 5, 200);
				break;

			case 3:
				playRace(balance, 7, 350);
				break;

			case 4:
				playRace(balance, 10, 500);
				break;

			case 5:
				cout << "Returning to Game Menu\n" << endl;
				return;
			default:
				cout << "Invalid selection." << endl;
				break;
			}

		}*/

int main()
{
	// ACCOUNT SYSTEM
	Account accounts[MAX_ACCOUNTS];
	int accountCount = 0;
	int currentAccount = -1;
	int choice;
	string username;
	string password;

	// read saved accounts from file
	ifstream inFile("accounts.txt");
	if (inFile)
	{
		while (accountCount < MAX_ACCOUNTS &&
			inFile >> accounts[accountCount].username
			>> accounts[accountCount].password
			>> accounts[accountCount].balance)
		{
			accountCount++;
		}
		inFile.close();
	}

	// save all accounts and balances
	auto saveAccounts = [&]()
		{
			ofstream outFile("accounts.txt");
			for (int i = 0; i < accountCount; i++)
			{
				outFile << accounts[i].username << " " << accounts[i].password << " " << accounts[i].balance << endl;
			}
		};

	// login and sign in
	while (currentAccount == -1)
	{
		cout << "CASINO GAME\n" << endl;
		cout << "1. Login" << endl;
		cout << "2. Create Account" << endl;
		cout << "3. Exit" << endl;
		cout << "\nChoose an option: ";
		cin >> choice;

		if (choice == 3)
		{
			cout << "Goodbye!" << endl;
			return 0;
		}
		else if (choice == 1)
		{
			cout << "\nUsername: ";
			cin.ignore(INT_MAX, '\n');
			cin >> username;
			cout << "Password: ";
			cin >> password;

			for (int i = 0; i < accountCount; i++)
			{
				if (accounts[i].username == username && accounts[i].password == password)
				{
					currentAccount = i;
					break;
				}
			}

			if (currentAccount != -1)
			{
				cout << "\nLogin successful!" << endl;
				cout << "Welcome, " << accounts[currentAccount].username << "!" << endl;
				cout << "Your balance: $" << accounts[currentAccount].balance << endl;
			}
			else
			{
				cout << "\nInvalid username or password." << endl;
			}
		}
		else if (choice == 2)
		{
			if (accountCount >= MAX_ACCOUNTS)
			{
				cout << "\nThe maximum of 5 accounts has been reached." << endl;
				continue;
			}

			cout << "\nCreate username: ";
			cin >> username;
			bool usernameExists = false;
			for (int i = 0; i < accountCount; i++)
			{
				if (accounts[i].username == username)
				{
					usernameExists = true;
					break;
				}
			}
			if (usernameExists)
			{
				cout << "Username already exists." << endl;
				continue;
			}

			cout << "Create password: ";
			cin >> password;

			accounts[accountCount].username = username;
			accounts[accountCount].password = password;
			accounts[accountCount].balance = 1000;
			currentAccount = accountCount;
			accountCount++;
			saveAccounts();

			cout << "\nAccount created successfully!" << endl;
			cout << "Welcome, " << username << "!" << endl;
			cout << "Starting balance: $1000" << endl; //  new account starts with a balance of $1000
		}
		else
		{
			cout << "\nInvalid choice. Please enter login, create account, or exit." << endl;
			cin.clear();
			cin.ignore(INT_MAX, '\n');
		}
	}

	// synchronize the current account balance to the balance
	balance = accounts[currentAccount].balance;


	bool bjButtonPressed = false;
	bool bjButtonUp = false;
	bool slotsButtonPressed = false;
	bool slotsButtonUp = false;
	bool rouletteButtonPressed = false;
	bool rouletteButtonUp = false;
	bool horseRaceButtonPressed = false;
	bool horseRaceButtonUp = false;
	bool exitButtonPressed = false;
	bool exitButtonUp = false;
	SetConfigFlags(FLAG_WINDOW_RESIZABLE); // allows window to be resized - Dom
	InitWindow(BASE_WIDTH, BASE_HEIGHT, "CasinoGame"); // initializes window with base width and height resolution - Dom
	SetTargetFPS(60);
	InitAudioDevice(); // initializes audio device - Dom
	casinoAudio.loadAll();

	background = LoadTexture("assets/Win98-background.png"); // gets background image from assets folder and loads it in memory - Dom
	Texture2D gameOverScreen = LoadTexture("assets/gameOver.png"); // gets game over image from assets folder and loads it in memory - Dom
	chipTextures = { {"chip1", LoadTexture("assets/Chips/chip1.png")}, {"chip5", LoadTexture("assets/Chips/chip5.png")}, {"chip10", LoadTexture("assets/Chips/chip10.png")}, {"chip25", LoadTexture("assets/Chips/chip25.png")} , { "chip100", LoadTexture("assets/Chips/chip100.png") }, { "chip500", LoadTexture("assets/Chips/chip500.png") }, { "chip1000", LoadTexture("assets/Chips/chip1000.png") }, {"chip5000", LoadTexture("assets/Chips/chip5000.png") }, {"chip25000", LoadTexture("assets/Chips/chip25000.png") }, {"chip100000", LoadTexture("assets/Chips/chip100000.png") } };
	cardTextures = { {"back", LoadTexture("assets/Deck Assets/CB.png")}, { "2", LoadTexture("assets/Deck Assets/2.png") }, {"3", LoadTexture("assets/Deck Assets/3.png")}, {"4", LoadTexture("assets/Deck Assets/4.png")}, {"5", LoadTexture("assets/Deck Assets/5.png")}, {"6", LoadTexture("assets/Deck Assets/6.png")}, {"7", LoadTexture("assets/Deck Assets/7.png")}, {"8", LoadTexture("assets/Deck Assets/8.png")}, {"9", LoadTexture("assets/Deck Assets/9.png")}, {"10", LoadTexture("assets/Deck Assets/10.png")}, {"Jack", LoadTexture("assets/Deck Assets/Jack.png")}, {"Queen", LoadTexture("assets/Deck Assets/Queen.png")}, {"King", LoadTexture("assets/Deck Assets/King.png")}, {"Ace", LoadTexture("assets/Deck Assets/Ace.png")} };
	fontInterRegular = LoadFontEx("assets/InterRegular.ttf", 64, NULL, 0); // gets font from assets folder and loads it in memory - Dom
	SetTextureFilter(fontInterRegular.texture, TEXTURE_FILTER_BILINEAR); // smooths scaled font glyphs - Zane
	Music backgroundMusic = LoadMusicStream("assets/Audio/music.mp3"); // gets background music from assets folder and loads it in memory - Dom
	PlayMusicStream(backgroundMusic); // plays background music - Dom
	SetMusicVolume(backgroundMusic, 0.1f); // lowers music to ambient level - Zane

	canvas = LoadRenderTexture(BASE_WIDTH, BASE_HEIGHT); // creates a render texture to scale to and render our window within - Dom
	SetTextureFilter(canvas.texture, TEXTURE_FILTER_BILINEAR); // smooths scaled font glyphs - Zane

	Rectangle blackjackButton = { 100, 200, basicButtonScaleXY.x, basicButtonScaleXY.y }; // button to play blackjack (x, y, width, height) - Dom
	Rectangle slotsButton = { 100, 300, basicButtonScaleXY.x, basicButtonScaleXY.y }; // button to play slots (x, y, width, height) - Dom
	Rectangle rouletteButton = { 100, 400, basicButtonScaleXY.x, basicButtonScaleXY.y }; // button to play roulette (x, y, width, height) - Dom
	Rectangle horseRaceButton = { 100, 500, basicButtonScaleXY.x, basicButtonScaleXY.y }; // button to play horse race (x, y, width, height) - Dom
	Rectangle exitButton = { 100, 980, basicButtonScaleXY.x, basicButtonScaleXY.y }; // button to exit game (x, y, width, height) - Dom
	Game* game = nullptr;

	// this block renders all our textures and text - Dom
	while (!WindowShouldClose())
	{
		bool returnedToMenuThisFrame = false;
		UpdateMusicStream(backgroundMusic); // updates background music - Dom
		mousePosition = GetMousePosition(); // gets mouse position - Dom
		scale = min(GetScreenWidth() / BASE_WIDTH, GetScreenHeight() / BASE_HEIGHT); // determining scale for render window - Dom
		offsetX = (GetScreenWidth() - BASE_WIDTH * scale) * 0.5f; // determining offset for render window - Dom
		offsetY = (GetScreenHeight() - BASE_HEIGHT * scale) * 0.5f; // determining offset for render window - Dom
		BeginTextureMode(canvas); // sets the render texture as the target for drawing - Dom
		if (game == nullptr)
		{
			DrawTexture(background, 0, 0, WHITE);
			DrawTextEx(fontInterRegular, "Casino Game", { 800, 100 }, 50, 2, BLACK);
			DrawTextEx(fontInterRegular, ("Balance: $" + to_string(balance)).c_str(), { 800, 200 }, 30, 2, BLACK);
			DrawRectangleRec(blackjackButton, LIGHTGRAY); // draws the button to play blackjack - Dom
			DrawTextEx(fontInterRegular, "Blackjack", { blackjackButton.x + blackjackButton.width + 25, (blackjackButton.y + (blackjackButton.height / 3)) }, 30, 2, BLACK);
			DrawRectangleRec(slotsButton, LIGHTGRAY); // draws the button to play slots - Dom
			DrawTextEx(fontInterRegular, "Slots", { slotsButton.x + slotsButton.width + 25, (slotsButton.y + (slotsButton.height / 3)) }, 30, 2, BLACK);
			DrawRectangleRec(rouletteButton, LIGHTGRAY); // draws the button to play roulette - Dom
			DrawTextEx(fontInterRegular, "Roulette", { rouletteButton.x + rouletteButton.width + 25, (rouletteButton.y + (rouletteButton.height / 3)) }, 30, 2, BLACK);
			DrawRectangleRec(horseRaceButton, LIGHTGRAY	); // draws the button to play horse race - Dom
			DrawTextEx(fontInterRegular, "Horse Race", { horseRaceButton.x + horseRaceButton.width + 25, (horseRaceButton.y + (horseRaceButton.height / 3)) }, 30, 2, BLACK);
			DrawRectangleRec(exitButton, LIGHTGRAY); // draws the button to exit game - Dom
			DrawTextEx(fontInterRegular, "Exit", { exitButton.x + exitButton.width + 25, (exitButton.y + (exitButton.height / 3)) }, 30, 2, BLACK);

			if (bjButtonPressed)
			{
				PlaySound(casinoAudio.buttonPress);
				game = new Blackjack();
			}
			if (bjButtonUp)
			{
				DrawRectangleRec(blackjackButton, DARKGRAY);
			}
			if (slotsButtonPressed)
			{
				PlaySound(casinoAudio.buttonPress);
				game = new Slots();
			}
			if (slotsButtonUp)
			{
				DrawRectangleRec(slotsButton, DARKGRAY);
			}
			if (rouletteButtonPressed)
			{
				PlaySound(casinoAudio.buttonPress);
				game = new Roulette();
			}
			if (rouletteButtonUp)
			{
				DrawRectangleRec(rouletteButton, DARKGRAY);
			}
			if (horseRaceButtonPressed)
			{
				PlaySound(casinoAudio.buttonPress);
				game = new HorseRace();
			}
			if (horseRaceButtonUp)
			{
				DrawRectangleRec(horseRaceButton, DARKGRAY);
			}
			if (exitButtonPressed)
			{
				PlaySound(casinoAudio.buttonPress);
				cout << "Exit button triggered" << endl;
				break;
			}
			if (exitButtonUp)
			{
				DrawRectangleRec(exitButton, DARKGRAY);
			}
		}

		if (game != nullptr)
		{
			game->play();
			if (returnToMenu)
			{
				delete game;
				game = nullptr;
				returnedToMenuThisFrame = true;
				returnToMenu = false;
			}
		}
		if (balance <= 0 && game != nullptr)
		{
			cout << "Game over triggered. Balance: " << balance << endl;
			DrawTexture(gameOverScreen, 0, 0, WHITE);
			break;
		}
		EndTextureMode();

		Rectangle sourceRec = { 0.0f, 0.0f, BASE_WIDTH, -BASE_HEIGHT }; // source rectangle for render texture - Dom
		Rectangle destRec = { offsetX, offsetY, BASE_WIDTH * scale, BASE_HEIGHT * scale }; // destination rectangle for render texture - Dom

		//all of these are getting the mouse position and checking if the mouse is over the button and if the mouse button is down or up - Dom
		bjButtonPressed = (CheckCollisionPointRec(mousePosition, scale_transform_rect(blackjackButton)) && IsMouseButtonPressed(MOUSE_BUTTON_LEFT));
		bjButtonUp = (CheckCollisionPointRec(mousePosition, scale_transform_rect(blackjackButton)) && IsMouseButtonUp(MOUSE_BUTTON_LEFT));
		slotsButtonPressed = (CheckCollisionPointRec(mousePosition, scale_transform_rect(slotsButton)) && IsMouseButtonPressed(MOUSE_BUTTON_LEFT));
		slotsButtonUp = (CheckCollisionPointRec(mousePosition, scale_transform_rect(slotsButton)) && IsMouseButtonUp(MOUSE_BUTTON_LEFT));
		rouletteButtonPressed = (CheckCollisionPointRec(mousePosition, scale_transform_rect(rouletteButton)) && IsMouseButtonPressed(MOUSE_BUTTON_LEFT));
		rouletteButtonUp = (CheckCollisionPointRec(mousePosition, scale_transform_rect(rouletteButton)) && IsMouseButtonUp(MOUSE_BUTTON_LEFT));
		horseRaceButtonPressed = (CheckCollisionPointRec(mousePosition, scale_transform_rect(horseRaceButton)) && IsMouseButtonPressed(MOUSE_BUTTON_LEFT));
		horseRaceButtonUp = (CheckCollisionPointRec(mousePosition, scale_transform_rect(horseRaceButton)) && IsMouseButtonUp(MOUSE_BUTTON_LEFT));
		exitButtonPressed = (!returnedToMenuThisFrame && CheckCollisionPointRec(mousePosition, scale_transform_rect(exitButton)) && IsMouseButtonPressed(MOUSE_BUTTON_LEFT));
		exitButtonUp = (CheckCollisionPointRec(mousePosition, scale_transform_rect(exitButton)) && IsMouseButtonUp(MOUSE_BUTTON_LEFT));


		//draws the scaled canvas with all elements drawn within it to the window - Dom
		BeginDrawing();
		ClearBackground(BLACK);
		DrawTexturePro(canvas.texture, sourceRec, destRec, { 0, 0 }, 0.0f, WHITE); // draws the scaled and offset canvas to the window - Dom
		EndDrawing();
		accounts[currentAccount].balance = balance;
		saveAccounts();
	}

	StopMusicStream(backgroundMusic); // stops the background music - Dom

	accounts[currentAccount].balance = balance;
	saveAccounts();

	// unloads all textures and audio from memory - Dom
	UnloadTexture(gameOverScreen);
	UnloadMusicStream(backgroundMusic);
	UnloadRenderTexture(canvas);
	UnloadTexture(background);
	for (auto& element : cardTextures)
	{
		UnloadTexture(element.second);
	}
	delete game;
	CloseWindow();
	return 0;
}
