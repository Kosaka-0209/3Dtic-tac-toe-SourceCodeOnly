# include <Siv3D.hpp> // Siv3D v0.6.16
#include "Board.h"

void Main()
{
	//Scene::SetBackground(ColorF{ 0.6, 0.8, 0.7 });

	//ゲーム内部の解像度を固定
	Scene::SetResizeMode(ResizeMode::Keep);
	Scene::Resize(1920, 1080);

	//WindowSizeの変更を許可
	Window::SetStyle(WindowStyle::Sizable);

	//windowを最大化
	Window::Maximize;

	Board board;
	while (System::Update())
	{
		board.update();
		board.Draw();
		ClearPrint();
		Print << U"空きマス" << board.CountEmptyCells();

		if (board.IsDraw())
		{
			Print << U"引き分け";
		}
		else if (board.IsGameOver())
		{
			if (board.GetCurrentPlayer() == Player::Player1)
			{
				Print << U"プレイヤー1の勝利";
			}
			else
			{
				Print << U"プレイヤー2の勝利";
			}
		}
		else
		{
			if (board.GetCurrentPlayer() == Player::Player1)
			{
				Print << U"手番:プレイヤー1";
			}
			else
			{
				Print << U"手番:プレイヤー2";
			}
		}
	}
}
