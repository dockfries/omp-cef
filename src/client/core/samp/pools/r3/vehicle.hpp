#pragma once

#include "samp/pools/game_pool.hpp"
#include <sampapi/0.3.7-R3/CVehicle.h>
#include <sampapi/0.3.7-R3/CVehiclePool.h>

class VehiclePool_R3 : public IVehiclePool
{
public:
    VehiclePool_R3() = default;

    int Find(CVehicle* vehiclePtr) override
    {
        auto* netGame = sampapi::v037r3_0::RefNetGame();
        if (!netGame || !netGame->m_pPools || !netGame->m_pPools->m_pVehicle) {
            return -1;
        }

        return netGame->m_pPools->m_pVehicle->Find(vehiclePtr);
    }
};