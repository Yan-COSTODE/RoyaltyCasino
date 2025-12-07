#pragma once

#pragma region Screen Values
#define SCALE 0.75f
#define SCREEN_WIDTH SCREEN_WIDTH_RAW * SCALE
#define SCREEN_WIDTH_RAW 1920
#define SCREEN_HEIGHT SCREEN_HEIGHT_RAW * SCALE
#define SCREEN_HEIGHT_RAW 1080
#pragma endregion

#pragma region General Path
#define RES_FILEPATH "Resources/res/"
#define FONT_FILEPATH "Resources/fonts/"
#pragma endregion

#pragma region Fonts
#define ANCIENT_FONT_FILEPATH FONT_FILEPATH "atwriter.ttf"
#pragma endregion

#pragma region Card Path
#define SPADE_CARD "Spade"
#define HEART_CARD "Heart"
#define CLOVER_CARD "Clover"
#define DIAMOND_CARD "Diamond"
#define ACE_CARD "Ace.png"
#define TWO_CARD "Two.png"
#define THREE_CARD "Three.png"
#define FOUR_CARD "Four.png"
#define FIVE_CARD "Five.png"
#define SIX_CARD "Six.png"
#define SEVEN_CARD "Seven.png"
#define EIGHT_CARD "Eight.png"
#define NINE_CARD "Nine.png"
#define TEN_CARD "Ten.png"
#define JACK_CARD "Jack.png"
#define QUEEN_CARD "Queen.png"
#define KING_CARD "King.png"
#define BACK_CARD "Back.png"
#pragma endregion

#pragma region Colors
#define COLOR_PEACE Color(164, 176, 190)
#define COLOR_BAY_WHARF Color(116, 125, 140)
#define COLOR_WHITE Color(255, 255, 255)
#define COLOR_PRESTIGE Color(47, 53, 66)
#define COLOR_UFO_GREEN Color(46, 213, 115)
#define COLOR_WATERMELON Color(255, 71, 87)
#pragma endregion

#pragma region Position
#define LIST_LAYOUT(_elements, _position) ((1.0f / (_elements + 1.0f)) * _position)
#define SCREEN_RELATIVE_PIVOT(_width, _height, _widthPivot, _heightPivot, _object) SCREEN_WIDTH * _width - _object.getGlobalBounds().width * _widthPivot, SCREEN_HEIGHT * (1 - _height) - _object.getGlobalBounds().height * _heightPivot
#define SCREEN_RELATIVE(_width, _height, _object) SCREEN_RELATIVE_PIVOT(_width, _height, 0.5f, 0.5f, _object)
#define OBJECT_RELATIVE_PIVOT(_width, _height, _widthPivot, _heightPivot, _reference, _object) _reference.getPosition().x + _reference.getGlobalBounds().width * _width - _object.getGlobalBounds().width * _widthPivot , _reference.getPosition().y + _reference.getGlobalBounds().height * (1 - _height) - _object.getGlobalBounds().height * _heightPivot
#define OBJECT_RELATIVE(_width, _height, _reference, _object) OBJECT_RELATIVE_PIVOT(_width, _height, 0.5f, 0.5f, _reference, _object)
#define POSITION_PIVOT(_width, _height, _widthPivot, _heightPivot, _object) (_width) * SCALE - _object.getGlobalBounds().width * _widthPivot, (SCREEN_HEIGHT_RAW - _height) * SCALE - _object.getGlobalBounds().height * _heightPivot
#define POSITION(_width, _height, _object) POSITION_PIVOT(_width, _height, 0.5, 0.5, _object)
#define DOUBLE(_toDouble) _toDouble, _toDouble
#pragma endregion

#pragma region Card Position
#define DECK_STACK(_object) POSITION_PIVOT(SCREEN_WIDTH_RAW * 0.8, SCREEN_HEIGHT_RAW + 29, 0.5, 0, _object)
#define DEALER_STACK(_object) POSITION_PIVOT(SCREEN_WIDTH_RAW * 0.5 + 123, SCREEN_HEIGHT_RAW + 208, 0.5, 0, _object)
#define PLAYER_1_ROTATION 19.2f
#define PLAYER_1_STACK(_object) POSITION(293, 506, _object)
#define PLAYER_2_ROTATION 11.4f
#define PLAYER_2_STACK(_object) POSITION(607, 411, _object)
#define PLAYER_3_STACK(_object) POSITION_PIVOT(SCREEN_WIDTH_RAW * 0.5, 275, 0.5, 1, _object)
#define PLAYER_4_ROTATION -11.4f
#define PLAYER_4_STACK(_object) POSITION(SCREEN_WIDTH_RAW - 623, 388, _object)
#define PLAYER_5_ROTATION -19.2f
#define PLAYER_5_STACK(_object) POSITION(SCREEN_WIDTH_RAW - 285, 466, _object)
#define CARD_OFFSET 30
#define STACK_OFFSET 110
#define SIDEWAY_OFFSET -100
#define BET_OFFSET -150
#define POINT_OFFSET 80
#pragma endregion

#pragma region Splash Screen
#define SPLASH_STATE_SHOW_TIME 1.5f
#define SPLASH_SCENE_BACKGROUND_FILEPATH RES_FILEPATH "SplashScreen.png"
#pragma endregion

#pragma region Blackjack
#define BLACKJACK_BACKGROUND_FILEPATH RES_FILEPATH "BlackjackTable.png"
#define PAUSE_BUTTON_FILEPATH RES_FILEPATH "Pause Button.png"
#define POINTER_FILEPATH RES_FILEPATH "Pointer.png"
#define INSURANCE_TIME 5
#define STATE_ROUND_BET 89
#define STATE_ROUND_START_1 90
#define STATE_ROUND_START_2 91
#define STATE_ROUND_INSURANCE 92
#define STATE_ROUND_DECISION 93
#define STATE_ROUND_END 94
#define DRAWING_DELAY 0.5
#define PLAYING_DELAY 1
#define STATE_DELAY 2
#define POPUP_DURATION 2
#pragma endregion

#pragma region Game Over
#define TIME_BEFORE_GAME_OVER 2
#define RETRY_BUTTON_FILEPATH RES_FILEPATH "Retry Button.png"
#pragma endregion

#pragma region Main Menu
#define MAIN_MENU_BACKGROUND_FILEPATH RES_FILEPATH "Background.png"
#define MAIN_MENU_TITLE_FILEPATH RES_FILEPATH "Logo.png"
#define MAIN_MENU_BUTTON_FILEPATH RES_FILEPATH "MidSlot.png"
#define MAIN_MENU_BUTTON_LOCKED_FILEPATH RES_FILEPATH "MidSlotLocked.png"
#define MAIN_MENU_BIG_BUTTON_FILEPATH RES_FILEPATH "BigSlot.png"
#define MAIN_MENU_BIG_BUTTON_LOCKED_FILEPATH RES_FILEPATH "BigSlotLocked.png"
#define CLICK_DEBUG_DELAY 0.1
#define HOVER_SCALE_MUL 1.1
#pragma endregion

#pragma region Pause Menu
#define PAUSE_MENU_BACKGROUND_FILEPATH RES_FILEPATH "Main Menu Background.png"
#define RESUME_BUTTON_FILEPATH RES_FILEPATH "Resume Button.png"
#define HOME_BUTTON_FILEPATH RES_FILEPATH "Home Button.png"
#pragma endregion