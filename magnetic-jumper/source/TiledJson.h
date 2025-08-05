/*********************************************************************/
// * \file   TiledJson.h
// * \brief  TiledJson‚Ìƒwƒbƒ_ƒtƒ@ƒCƒ‹
// *
// * \author —é–Ø—T‹H
// * \date   2025/7/25
/*********************************************************************/

#pragma once
#include <string>
#include "TiledMap.h"

namespace tiled
{
	TiledMap* CreateMapData(const std::string path, const std::string jsonName);
}

