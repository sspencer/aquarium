// Fantail goldfish, seahorse, diamond shoal, sailfish, boxfish and a ray.
// clang-format off
static const char *fantail[] = {
    " ####       ######",
    "#3443#    ##333333##",
    "#43332#  #3344333333#",
    " #43332##34433333##33#",
    "  #4222233333333#55#3#",
    "   #222223323323#5##32#",
    "  #42221223223222##223#",
    " #43221#1222222222222#",
    "#43321# #12222444444#",
    "#3321#   #114444444#",
    "#31##     ###444###",
    " ##        #22##",
    "          #21#",
    "          ###",
    NULL
};
// clang-format on
// clang-format off
static const char *horse[] = {
    "     #  #",
    "    #3##3#",
    "   #233333##",
    "  #233334##3#",
    "  #23233#5#2####",
    "   #122233224444#",
    "    #1222#######",
    "   #3322#",
    " ##332443#",
    "#432224443#",
    " #42224443#",
    "#432224443#",
    " ##222443#",
    "   #1223#",
    "    #22#",
    "     #32#  ###",
    "      #32##43#",
    "       #3333#",
    "        ####",
    NULL
};
// clang-format on
// clang-format off
static const char *diamond[] = {
    "     #",
    "    #4#",
    "#  #343#",
    "#3#33333#",
    " #23322#2#",
    "#2#22444#",
    "#  #141#",
    "    #1#",
    "     #",
    NULL
};
// clang-format on
// clang-format off
static const char *sail[] = {
    "         ##",
    "         #3#",
    "   #   ##343#",
    "  #3# #334343#",
    " #32##33434343#",
    " #32#1121212121####",
    "  #2322222222223333##",
    "   #2333333333333#233#########",
    "  #211111111111111122222222222#",
    " #21##44444444444444##########",
    "#21#  #####444#####",
    "###       #21#",
    "          ###",
    NULL
};
// clang-format on
// clang-format off
static const char *cube[] = {
    "        ##  ##",
    "    ####33##33#",
    "   #34444444443#",
    "   #32232232##2#",
    "## #2232232#54##",
    "#3##2322322#5###",
    "#33222222222##2##",
    "#2##232232232222#",
    "## #11111111111#",
    "   #44444444444#",
    "    ############",
    NULL
};
// clang-format on
// clang-format off
static const char *ray[] = {
    "       ###",
    "        #3###",
    "         #233##",
    "          #2233##",
    "        ##3222333###",
    "     ###223323322333##",
    "#####11222222222222#23#",
    "      ###4444444444444#",
    "         #1222333#####",
    "         #12233##",
    "        #1233##",
    "       #123##",
    "      #13##",
    "      ###",
    NULL
};
// clang-format on
static const Color palettes[][6] = {{INK, 0xac1838, 0xf54920, 0xffac25, 0xfff0bb, 0xffffff},
                                    {INK, 0x962052, 0xf64372, 0xff93a9, 0xffdd77, 0xffffff},
                                    {INK, 0x08625c, 0x1acd97, 0x83ffcc, 0xf2ffc7, 0xffffff},
                                    {INK, 0x194365, 0x02999a, 0x68f8fc, 0xffffe9, 0xffffff},
                                    {INK, 0x933241, 0xf7264c, 0xffda50, 0xfff9db, 0xffffff},
                                    {INK, 0x45379c, 0x8361eb, 0xe5a1ff, 0xffeffe, 0xffffff}};
static const char **sprites[] = {fantail, horse, diamond, sail, cube, ray};
static const int widths[] = {23, 17, 10, 31, 17, 23}, heights[] = {14, 19, 9, 13, 11, 14};
