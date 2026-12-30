#pragma once
#include <Siv3D.hpp>

enum class Cell
{
	Empty,
	RedCircle,
	BlueCross,
	GreenTriangle
};

enum class Player
{
	Player1,
	Player2
};

struct CellPosition
{
	int y;
	int z;
	int x;
};

class Board
{
public:
	Board();
	static constexpr int side = 3;//y高さ、z奥行、x横、ともに3
	int CountEmptyCells() const;
	Player GetCurrentPlayer() const;
	void update();
	void Draw() const;
	void Reset();

	bool IsGameOver() const
	{
		return m_isGameOver;
	}

	bool IsDraw() const
	{
		return m_isDraw;
	}

private:
	Rect GetCellRect(int y, int z, int x) const;
	void ChangeTurn();

	//board[y][z][x] 
	Cell m_board[side][side][side]{};

	//マスの大きさ
	static constexpr int CellSize = 150;

	//描画開始X座標
	static constexpr int startX = 185;

	//描画開始Y座標
	static constexpr int startY = 305;

	//マス同士の隙間
	static constexpr int gap = 10;

	//階と階の間隔
	static constexpr int floorGap = 70;

	//1階の横幅
	static constexpr int floorWidth = CellSize * side + gap * (side - 1);

	//線の太さ
	static constexpr double lineThickness = 8.0;

	//〇の描画
	//半径
	static constexpr double circleRadius = 50.0;

	//×の描画
	static constexpr double crossSize = 40.0;
	const Vec2 diagonal1{ crossSize,crossSize };
	const Vec2 diagonal2{ crossSize,-crossSize };

	//△の描画
	static constexpr double triangleSize = 110.0;

	//現在選択している駒
	Cell m_selectedCell = Cell::RedCircle;

	//現在の手番
	Player m_currentPlayer = Player::Player1;

	//3つの駒が同じか
	static bool IsSameLine(Cell a, Cell b, Cell c);
	bool CheckWin();

	bool m_isGameOver = false;
	bool m_isDraw = false;

	//勝利したマスを記憶する(そろったマスを黄色にするため)
	bool m_winCells[side][side][side]{};
	void SetWinLine(CellPosition a, CellPosition b, CellPosition c)
		;
};
