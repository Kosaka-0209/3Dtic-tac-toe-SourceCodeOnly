#include "Board.h"
#include <Siv3D.hpp>  
#include <cmath>

Board::Board()
{
	//m_board[0][0][0] = Cell::RedCircle;
	//m_board[1][1][1] = Cell::BlueCross;
	//m_board[2][2][2] = Cell::GreenTriangle;
}

int Board::CountEmptyCells() const
{
	int emptyCells = 0;
	for (int y = 0; y < side; ++y)
	{
		for (int z = 0; z < side; ++z)
		{
			for (int x = 0; x < side; ++x)
			{
				if (m_board[y][z][x] == Cell::Empty)
				{
					emptyCells++;
				}
			}
		}
	}
	return emptyCells;
}

Player Board::GetCurrentPlayer() const
{
	return m_currentPlayer;
}

void Board::update()
{
	//Rキーでリセット
	if (KeyR.down())
	{
		Reset();
		return;
	}

	if (m_isGameOver)
	{
		return;
	}

	//1キーで〇,2キーで×,3キーで△
	if (Key1.down())
	{
		m_selectedCell = Cell::RedCircle;
	}
	else if (Key2.down())
	{
		m_selectedCell = Cell::BlueCross;
	}
	else if (Key3.down())
	{
		m_selectedCell = Cell::GreenTriangle;
	}

	//クリックしたときだけ3重ループに入るようにする
	if (!MouseL.down())return;
	for (int y = 0; y < side; ++y)
	{
		for (int z = 0; z < side; ++z)
		{
			for (int x = 0; x < side; ++x)
			{
				const Rect rect = GetCellRect(y, z, x);
				if (m_board[y][z][x] == Cell::Empty && rect.leftClicked())
				{
					//駒を置く
					m_board[y][z][x] = m_selectedCell;

					//勝利判定
					if (CheckWin())
					{
						m_isGameOver = true;
						return;
					}

					//引き分け判定
					if (CountEmptyCells() == 0)
					{
						m_isDraw = true;
						m_isGameOver = true;
						return;
					}

					//手番変更
					ChangeTurn();
					return;
				}
			}
		}
	}
}

void Board::Draw() const
{
	for (int y = 0; y < side; ++y)
	{
		for (int z = 0; z < side; ++z)
		{
			for (int x = 0; x < side; ++x)
			{ 
				const Rect rect = GetCellRect(y, z, x);
				const Vec2 center = rect.center();

				//薄く駒を表示させる
				Cell displayCell = m_board[y][z][x];
				double alpha = 1.0;

				//図形の上にマウスカーソルが存在していたら、水色にする
				if (rect.mouseOver() && displayCell == Cell::Empty)
				{
					displayCell = m_selectedCell;
					alpha = 0.35;
					rect.draw(ColorF{ 0.2,0.8,1.0,0.3 });
				}

				//勝利したマスを黄色くする
				if (m_winCells[y][z][x])
				{
					const double alpha = 0.5 + 0.3 * std::sin(Scene::Time() * 4.0);
					rect.draw(ColorF{ 1.0,0.8,0.0,alpha});
				}

				rect.drawFrame(2, Palette::White);

				switch (displayCell)
				{
					case Cell::Empty:
					{
						break;
					}
					case Cell::RedCircle:
					{
						Circle{ center, circleRadius }.drawFrame(lineThickness, ColorF{ Palette::Red,alpha });
						break;
					}
					case Cell::BlueCross:
					{
						Line{ center - diagonal1, center + diagonal1 }.draw(lineThickness, ColorF{ Palette::Blue,alpha });
						Line{ center - diagonal2, center + diagonal2 }.draw(lineThickness, ColorF{ Palette::Blue,alpha });
						break;
					}
					case Cell::GreenTriangle:
					{
						//正三角形の高さ
						const double height = triangleSize * std::sqrt(3.0) / 2.0;
						const Vec2 top = center + Vec2{ 0,-height / 2.0 };
						const Vec2 bottomLeft = center + Vec2{ -triangleSize / 2.0,height / 2.0 };
						const Vec2 bottomRight = center + Vec2{ triangleSize / 2.0 ,height / 2.0 };
						Triangle{ top,bottomLeft,bottomRight }.drawFrame(lineThickness, ColorF{ Palette::Green,alpha });
						break;
					}
				}
			}
		}
	}
}

void Board::Reset()
{
	//27マスをすべて空にする
	for (int y = 0; y < side; ++y)
	{
		for (int z = 0; z < side; ++z)
		{
			for (int x = 0; x < side; ++x)
			{
				m_board[y][z][x] = Cell::Empty;
				m_winCells[y][z][x] = false;
			}
		}
	}

	//手番をプレイヤー1に戻す
	m_currentPlayer = Player::Player1;

	//選択中の駒を〇に戻す
	m_selectedCell = Cell::RedCircle;

	//ゲーム終了状態を解除する
	m_isGameOver = false;

	//引き分け状態を解除する
	m_isDraw = false;
}

//図形の座標の取得
Rect Board::GetCellRect(int y, int z, int x) const
{
	const int posX = startX + x * (CellSize + gap) + y * (floorWidth + floorGap);
	const int posY = startY + z * (CellSize + gap);
	return Rect{ posX, posY,CellSize,CellSize };
}

//手番
void Board::ChangeTurn()
{
	if (m_currentPlayer == Player::Player1)
	{
		m_currentPlayer = Player::Player2;
	}
	else
	{
		m_currentPlayer = Player::Player1;
	}   
}

bool Board::IsSameLine(Cell a, Cell b, Cell c)
{
	//aがEmptyではなく、a = b = c ならば、bもcもEmptyではない
	return a != Cell::Empty && a == b && b == c;
}

bool Board::CheckWin() 
{
	//縦横
	for (int i = 0; i < side; ++i)
	{
		for (int j = 0; j < side; ++j)
		{
			//X軸の判定
			if (IsSameLine(m_board[i][j][0], m_board[i][j][1], m_board[i][j][2]))
			{
				SetWinLine({ i,j,0 }, { i,j,1 }, { i,j,2 });
				return true;
			}
			//Y軸の判定
			if (IsSameLine(m_board[0][i][j], m_board[1][i][j], m_board[2][i][j]))
			{
				SetWinLine({ 0,i,j }, { 1,i,j }, { 2,i,j });
				return true;
			}
			//Z軸の判定
			if (IsSameLine(m_board[i][0][j], m_board[i][1][j], m_board[i][2][j]))
			{
				SetWinLine({ i,0,j }, { i,1,j }, { i,2,j });
				return true;
			}
		}
	}

	//平面の斜め
	for (int i = 0; i < side; ++i)
	{
		//Y固定の斜め
		//左上から右下
		if (IsSameLine(m_board[i][0][0], m_board[i][1][1], m_board[i][2][2]))
		{
			SetWinLine({ i,0,0 }, { i,1,1 }, { i,2,2 });
			return true;
		}
		//右上から左下
		if (IsSameLine(m_board[i][0][2], m_board[i][1][1], m_board[i][2][0]))
		{
			SetWinLine({ i,0,2 }, { i,1,1 }, { i,2,0 });
			return true;
		}

		//Z固定の斜め
        //左下から右上
		if (IsSameLine(m_board[0][i][0], m_board[1][i][1], m_board[2][i][2]))
		{
			SetWinLine({ 0,i,0 }, { 1,i,1 }, { 2,i,2 });
			return true;
		}
		//右下から左上
		if (IsSameLine(m_board[0][i][2], m_board[1][i][1], m_board[2][i][0]))
		{
			SetWinLine({ 0,i,2 }, { 1,i,1 }, { 2,i,0 });
			return true;
		}

		//X固定の斜め
		//左下から右上
		if (IsSameLine(m_board[0][0][i], m_board[1][1][i], m_board[2][2][i]))
		{
			SetWinLine({ 0,0,i }, { 1,1,i }, { 2,2,i });
			return true;
		}
		//右下から左上
		if (IsSameLine(m_board[0][2][i], m_board[1][1][i], m_board[2][0][i]))
		{
			SetWinLine({ 0,2,i }, { 1,1,i }, { 2,0,i });
			return true;
		}
	}

	//立体の斜め
	//左奥の、左上から右下
	if (IsSameLine(m_board[2][0][0], m_board[1][1][1], m_board[0][2][2]))
	{
		SetWinLine({ 2,0,0 }, { 1,1,1 }, { 0,2,2 });
		return true;
	}
	//右奥の、右上から左下
	if (IsSameLine(m_board[2][0][2], m_board[1][1][1], m_board[0][2][0]))
	{
		SetWinLine({ 2,0,2 }, { 1,1,1 }, { 0,2,0 });
		return true;
	}
	//左手前の、左上から右下
	if (IsSameLine(m_board[2][2][0], m_board[1][1][1], m_board[0][0][2]))
	{
		SetWinLine({ 2,2,0 }, { 1,1,1 }, { 0,0,2 });
		return true;
	}
	//右手前の、右上から左下
	if (IsSameLine(m_board[2][2][2], m_board[1][1][1], m_board[0][0][0]))
	{
		SetWinLine({ 2,2,2 }, { 1,1,1 }, { 0,0,0 });
		return true;
	}

	return false;
}

void Board::SetWinLine(CellPosition a, CellPosition b, CellPosition c)
{
	m_winCells[a.y][a.z][a.x] = true;
	m_winCells[b.y][b.z][b.x] = true;
	m_winCells[c.y][c.z][c.x] = true;
}

