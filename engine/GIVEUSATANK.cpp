#include "GIVEUSATANK.hpp"
#include <dlfcn.h>
#include <thread>
#include <dispatch/dispatch.h>

spawnVehiculeFunc spawnVehicle = nullptr;

void GiveUsATank::Activate(){
    std::lock_guard<std::mutex> verrou(this->mtx);
    dispatch_async(dispatch_get_main_queue(),^{
        spawnVehicle(static_cast<int>(eSpawnVehicle::VEH_RHINO));
        spdlog::info("[GIVEUSATANK.cpp] success tank spawned");
    });
}

__attribute__((constructor))
void construct(){
    spawnVehicle = reinterpret_cast<spawnVehiculeFunc>(dlsym(RTLD_DEFAULT,"_Z8SpawnCari"));
    if(!spawnVehicle){
        spdlog::error("[GIVEUSATANK.cpp] error of connect SpawnCar to spawnVehicle.");
        return;
    }
    spdlog::info("[GIVEUSATANK.cpp] success of linking fonction, address: {}",*spawnVehicle);

    static GiveUsATank tank{4444};
    std::thread td(&GiveUsATank::Start,&tank);
    td.detach();
}