#include "BITCH_AND_MONEY.hpp"
#include <spdlog/spdlog.h>

bool BitchAndMoney::Activate(pid_t p,mach_vm_address_t addrPlayerInfo){
    mach_port_t task = this->getTask(p);
    if(task == TASK_NULL) return false;

    mach_vm_address_t addrMoney = addrPlayerInfo + static_cast<mach_vm_address_t>(208);
    mach_vm_address_t addrMoneyDisplay = addrPlayerInfo + static_cast<mach_vm_address_t>(212);

    int money = 0;
    bool ok = false;
    
    {
        std::lock_guard verrou(this->mtx);

        if(this->readValue(task,addrMoney,money)){
            spdlog::info("[DEBUG] money lu = {}", money);
            if(2147483647 - 250000 < money) money = 2147483647;
            else money += 250000;

            bool modifyMoney = this->modifyValue(task,addrMoney,money);
            bool modifyMoneyDisplay = this->modifyValue(task,addrMoneyDisplay,money);

            ok = modifyMoneyDisplay && modifyMoney;
        }
    }

    mach_port_deallocate(mach_task_self(),task);
    if(ok) return true;

    spdlog::info("[BITCH&MONEY.cpp] error modify value...");
    return false;
}