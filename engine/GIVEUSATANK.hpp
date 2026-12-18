#ifndef GIVEUSATANK_HPP
    #define GIVEUSATANK_HPP
    #include "class/Server.hpp"
    using spawnVehiculeFunc = void (*)(int);
    extern spawnVehiculeFunc spawnVehicle;

enum class eSpawnVehicle : int {
    VEH_LANDSTALKER=90,
    VEH_IDAHO=91,
    VEH_STINGER=92,
    VEH_LINERUNNER=93,
    VEH_PERENNIAL=94,
    VEH_SENTINEL=95,
    VEH_PATRIOT=96,
    VEH_FIRETRUCK=97,
    VEH_TRASHMASTER=98,
    VEH_STRETCH=99,
    VEH_MANANA=100,
    VEH_INFERNUS=101,
    VEH_BLISTA=102,
    VEH_PONY=103,
    VEH_MULE=104,
    VEH_CHEETAH=105,
    VEH_AMBULANCE=106,
    VEH_FBICAR=107,
    VEH_MOONBEAM=108,
    VEH_ESPERANTO=109,
    VEH_TAXI=110,
    VEH_KURUMA=111,
    VEH_BOBCAT=112,
    VEH_MRWHOOPEE=113,
    VEH_BFINJECTION=114,
    VEH_CORPSE=115,
    VEH_POLICE=116,
    VEH_ENFORCER=117,
    VEH_SECURICAR=118,
    VEH_BANSHEE=119,
    VEH_BUS=121,
    VEH_BARRACKS=123,
    VEH_COACH=127,
    VEH_CABBIE=128,
    VEH_STALLION=129,
    VEH_RUMPO=130,
    VEH_RCBANDIT=131,
    VEH_BELLYUP=132,
    VEH_MRWONGS=133,
    VEH_MAFIA=134,
    VEH_YARDIE=135,
    VEH_YAKUZA=136,
    VEH_DIABLOS=137,
    VEH_COLUMBIAN=138,
    VEH_HOODS=139,
    VEH_PANLANTIC=144,
    VEH_FLATBED=145,
    VEH_YANKEE=146,
    VEH_BORGNINE=148,
    VEH_TOYZ=149,
    VEH_RHINO=122,
    VEH_DODO=126,
    VEH_PREDATOR=120,
    VEH_SPEEDER=142,
    VEH_REEFER=143,
    VEH_GHOST=150,
};

    class GiveUsATank : public Server{
        public:
            GiveUsATank(int port) noexcept : Server(port){};
            ~GiveUsATank() noexcept = default;

        protected:
            void Activate() override;
    };
#endif