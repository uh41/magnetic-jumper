/*********************************************************************/
//* \file   mydraw.h
// * \brief  MyDrawModiGraph‚ÌÀ‘•
// *
// * \author —é–Ø—T‹H
// * \date   2025/7/24
/*********************************************************************/

#pragma once
#include "DxLib.h"

//‰æ‘œ‚Ì’†S‚Å‰ñ“]‚µ‚Ä•`Ê‚·‚é
void MyDrawModiGraph(MATRIX mView, VECTOR position, float zoom, float angle, int width, int height, int cgHandle);			// ‰æ‘œ‚ğŠg‘åEk¬E‰ñ“]‚µ‚Ä•`Ê‚·‚é

//‰æ‘œ‚Ì’†S‚Å‰ñ“]‚µ‚Ä•`Ê‚·‚é(¶‰E”½“]”Å)
void MyDrawTurnModiGraph(MATRIX mView, VECTOR position, float zoom, float angle, int width, int height, int cgHandle);		// ‰æ‘œ‚ğŠg‘åEk¬E‰ñ“]‚µ‚Ä•`Ê‚·‚é(¶‰E”½“]”Å)

//4“_‚ğw’è‚µ‚ÄlŠp‚ğ•`‚­
void MyDraw4PointBox(MATRIX mView, VECTOR pos[4], unsigned int Color, int FillFlag);										// 4“_‚ğw’è‚µ‚ÄlŠp‚ğ•`‚­

//‹éŒ`‚ğ•`‚­
void MyDrawBox(MATRIX mView, int x1, int y1, int x2, int y2, unsigned int Color, int FillFlag);								// ‹éŒ`‚ğ•`‚­

