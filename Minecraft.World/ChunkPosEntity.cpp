#include "stdafx.h"
#include "net.minecraft.world.entity.h"
#include "ChunkPos.h"

double ChunkPos::distanceToSqr(shared_ptr<Entity> e)
{
	double xPos = x * 16 + 8;
	double zPos = z * 16 + 8;

	double xd = xPos - e->x;
	double zd = zPos - e->z;

	return xd * xd + zd * zd;
}
