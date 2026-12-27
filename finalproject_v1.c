#include <stdio.h>
#include <stdlib.h>
#include <conio.h>
#include <math.h>
#include <string.h>

int nolen = 3, ctglen = 8, namelen = 4, desclen = 9, prclen = 5, totlen, ctgline[5];
const char *datafile = "fpstock.txt";
char mainmenu[5][26] = {"(T) Tambah Data\n", "(U) Ubah data\n", "(H) Hapus data\n", "(L) Tampilkan data\n", "(K) Keluar\n"}, 
ctg[6][26] = {"(1) Semen\n", "(2) Cat\n", "(3) Keramik\n", "(4) Sanitasi\n", "(5) Elektronik\n", "(6) Semua Kelompok\n"}, 
klpk[5][26] = {"Semen", "Cat", "Keramik", "Sanitasi", "Elektronik"},
col[4][26] = {"(K) Kelompok\n", "(N) Nama\n", "(D) Deskripsi\n", "(H) Harga\n"},
start[6][100] = {
    "=================================================================\n\n",
    "                 Aplikasi Manajemen Inventaris\n",
    "                         'Toko Bangunan'\n\n",
    "=================================================================\n\n",
    "Selamat datang! Direkomendasikan bagi pengguna baru untuk\n",
    "mengecek contoh format input data pada menu [(L) Tampilkan Data]\n\n"
};
char exitpic[48][150] = {
    "::::::::::::---:-----------------------------::::::::::::::::::::::::::::::::::::::::::::::::::::::::::---::::::::::::::::::::::",
    "::::::-----------------------------------/...----::::-:::-::----------:---------------------------------------------::::::::::::",
    ":::::::::--------==..==----------------....\\++=--:------------------------------------------------------------------------::::::",
    ":::::::::--:-:----=**++==---...----......@%/=++=--------------------------------------------------------------------------------",
    ":::::::--------------==++===***\\......@@%//+======-----------------------------------------------------------------------.....--",
    ":::::-::---------------===+++++**/%%%....++========+=----------/....==.....-------------------------------------------......\\..=",
    ":::--------------....====+**++++***.=====+++========++-------../..%\\++*+.....---------------------------------------.....@%#**##",
    "::::---====.......##****+=+***##**++*+=====+++=========-----=///%#%`+**+#%#.\\\\-------------/.....----------------......@@%#%%##*",
    "::::::::-=+*#...***++===+++**####*+=+++=====*.\\==========-=-=\\\\...%#*+#*#%##%\\\\-------....../...\\\\....-------......./@@@%##%%###",
    "...::::::--\\\\.###*##**+==+++==*###****+=-=+*###\\=-==========---.....#+*#*%%#%%\\\\+=--=/.....%#@@%#*................@@@@@%%%#%%%@@",
    ":. ...::::--\\....#**++++=+***+++*****+*+===+##*#+=-======+=====-=---\\+++*%%%#%%\\+...+#%%%%%#%%#*###%@.\\.......@@@@@@@%####%@@@@@",
    ".:::....:::::--....**++++==*#*######%#*+=+++*#***+=--====++++====----=+++\\%@@@@#*....+++#%%%#####%%@@%%%.@@@@@@@@@@@@@@@%%@@@@@@",
    "::::::::::::::::::...====++=+**********+++++++++=====-====+++++===---===+``@@%%##%%@\\\\.//%%@%%@@@@@@@@@@@@@@@@@@@@@@@@%%@@@@@@@@",
    " ..:::::::::::::-::::--=+===+...*+****##*++===+***+=========++++========///%@@%%%%@@%%%%@@@@@@@@@@@@@@@@@@@@@@@@@@@@@%@@@@@%@@@@",
    "     .:::::::::-:::::::::-------==\\\\%%%%#*+++=====**+=======+++++======*//@@@@@@@@@@%@@@@%%@@@@@@@@@@@@@@@@%@@@@@@@@@#%@@#%%@@@@",
    ".     .  ...:::::--:::::::::-------\\\\..%#*+=++++++===========+++========`@@@@@@%@@@@@@@@@%%%%@@@@@@@@@@@@............@@%#%%%%*#*",
    "::.       ..:.. .::.::::::...::---=--...*##*+++++====+=========++==./.../@@@@@%@@@@@@@@@@@@@@@@@@@@@@@@@//+....................#",
    "..:::..     .......:..... ......::--====\\..***+++======++==-====...//@@@%%@@@@@@@@@@%%@@@@%%%%%%%%%%@%%//*#*===------..........+",
    " ...... .    .::..::::::..........:----==.....=++======++++===+#%@%....#%%@@@.......@@%%@@%%##%...%%#%%`====---==-=------:-::-=-",
    " .  ....       .:::.::::::.::::::::::::---==-:-==+*=---===+=+=-......................\\%%.....%..=+#%%%#*...%#+=---+=----:----:--",
    "  .. .:.. ....   ..::::::.:::...::::::::::-----=...*+=...===++===------.......-+==+=+*#**...+..++######%%%%//==--=*++=-----=-::-",
    ": .......:.         ::::::::::......::::::::::::....-\\.##**++++==*..\\:------:--=.++++*#*+++++====\\..*#%%//+++=+=+==+===-===.\\-:-",
    ".:...:......:. .       .:.:::........::::...:::....:-...........\\\\%%*=..::---:::.\\=++=+*****==--===\\..../=+*=--++==--++=-:`#.\\.+",
    ":..::::::..:..::...     .:::..:::::...::.      .::...:::::...:..:\\..==**+=-.-::..:====++=**+==-==--==-..=-++---===---:--::\\\\.#*=",
    ":::.::..::.... ..:.::..  ...::..:::::..:.       ...:-::::::..:--:::--=====**\\\\....:=:...\\+***=----===-==-----+=---==---++--=-..*",
    "::::::::::::::..  .::::... ...:::.::::::.       . ....::--::::::-:-=*#%##++++..........::=+++=----=**++==-----==-::--:::---=+:\\=",
    "-::::::::::::::. .....::.   .. ..:::..::.      .:.......:::----:----.....##=/............=-=++======++====--=====+=====---------",
    "===-:.:::::::..:::::....::........:::::.....     ..:::....:.:::::::---:-...\\\\..%%.%##***....===+++==+=====.=========+===--:-----",
    "=--....-::::::..::...::::...:::.....::......      ..:-::.....:-:::.:.:--:--\\.......%%%###%..#...#**+*#*...#...==---====----::-::",
    "*.............:::::.::..::..:.......::.... .      ..::::.......:::-:.:..:::::.:\\......%%%%%#*#%##*#+=+*##**##.\\................-",
    "**#%##*.............:::::.:::::::::.::. ..     ...  ...::::.....:..::-:::::::::----..............++=====...\\##****#............*",
    "*###**###%*++**+/..\\.....------::::::. ......  .::  .:.:::::::::::::.::::---------:----.........\\+*#*+++=-.\\...%%###%%##%%%%####",
    "#*****#**####+++*.#*+.*++.....:::::::. .::.....:. ..::::::...::..:::::::::::::::::::--:-------:::.....*++==--.......***######%##",
    "#%%#%##########++=+#%*+==/........:::.  ... ....::::-:::.::..:.::::::::::::::::::::::::::::::::::--::..\\#+=++=--:...\\###########",
    "%%%%%%##%##%%###.#%#*+=./%%%#%.......\\..... ...::::::::::::::::::....::::::::::::::::::::::::::::::--::..-=+==+=---::+*#########",
    "%%%%%%####**####%#..++/.#*#%%%#%%...\\\\\\.... .:..::-::::::::::::::::::::..:::....::::::::::::::::::::::::.-\\.++=--+******########",
    "#######%##%%%##**+==//%%%%%%%%#%#####\\`:.........::::..:::::::::::::::::::::.::.:::::::::::::::::::::.:::.:...==-:..\\\\*****#####",
    "##*+*+*##%%%%#**+....%%@@%%%%%%%%%###\\``../.\\...`/........:::::::::::.::::::......:::::.::::::::::::::::::::::::--::-\\\\=++++****",
    "#%###*##%#...++*/.@%%%@@%%%%%%%%%%%%%```.//.\\\\..``...............::::::::::....:::.:::::::::::::::::::::::::..:...:::\\\\.==+*****",
    "%%#%#%%#...++=+\\\\@%#%%@@%##%#%%%%%%%%```:``%\\\\..``%%%%%%%................:::::::::::::::::::::::::::::::::::::...:...........+++",
    "%%%%%%#+====+=-``%%%%@@%%%%%%%%%%%%%%```.``%\\\\\\.```@%%%%%%%%%%%....................:::::::..:::::::::::::::::::....:...........=",
    "%%%%#//*++=---///%%%@@@%%%%%%%%%%%#%%#``.\\\\\\%``.``\\%@%%@@@%%%%%%%%%%%%.......................::::::::::::::::::::..............-",
    "%#../.==---../.%#%%@@@@%%%%%%%%%%%%%#%\\\\`.``%```.\\\\%%%%%%#%%%%%%@%%%%%%%%%%%%%%%........................:::::::::.... ..... .. .",
    "*.+===.......%%##%%@@@%%%%%#%%%%%%%%%%\\``.``#%`` \\`\\#*#%#%%%%%%@@@%%%@@%%%%%%%%%%%%%%%#**%%..........................  ....    .",
    "=+.......%%%%#*##%%@@%%%%%%#%%%%%%%%%%%\\\\.`\\\\#`` ``\\#%.....##%%%@@%%%@%%@%@@%%%%%%%%%%%%##%%%###****##.......................   ",
    "#.#%%%%%###%###%%%%%%%%%%%%%%%%%%%%%%%%\\\\..==*+\\../=+==+==+*#*.....%%%%%%%@%%%%.................*####.......###%#...............",
    "%%#%%%%%#%%##**#%%%%%%%%%###%%%%%%%@%%%%\\....+#............++++++*+##****####**+=+===-----=---===++====---==+*#.......%%%%%....*",
    "%%%#####%%%#**###%%%%%%%%%%%%%%%%%%%%%%%#%%%%##%%%%%%%%@@%%%%%%%%%#*%%%%%%%######%%%%%##%###%%%%%%%%%%%%%###*++=+++++++++**#####"
};

void printmain() {
    for (int i = 0; i < 6; i++) {
        printf("%s", start[i]);
    }
}

int setup() {
    FILE *data = fopen(datafile, "r");
    if (data == NULL) {
        return -1;
    }
    char category[26], name[51], desc[151], temp;
    int price, lines = 0;
    nolen = 3; ctglen = 8; namelen = 4; desclen = 9; prclen = 5;

    while(fscanf(data, "%25[^|]|%50[^|]|%150[^|]|%d%c", category, name, desc, &price, &temp) != EOF) {
        if (strlen(category) > ctglen) {
            ctglen = strlen(category);
        }
        if (strlen(name) > namelen) {
            namelen = strlen(name);
        }
        if (strlen(desc) > desclen) {
            desclen = strlen(desc);
        }
        if (log10(price) + 1 > prclen) {
            prclen = log10(price) + 1;
        }
        lines++;
    }
    if (log10(lines) + 1 > nolen) {
        nolen = log10(lines) + 1;
    }
    totlen = nolen + ctglen + namelen + desclen + prclen;
    fclose(data);
    return 0;
}

void display(int chosen, char menu[][26], int n) {
    if (strcmp(menu[0], "(1) Semen\n") == 0) {
        printf("Pilih kelompok:\n");
    } else if (strcmp(menu[0], "(K) Kelompok\n") == 0) {
        printf("Pilih kolom:\n");
    } else {
        printmain();
        printf("Pilih menu:\n");
    }
    for (int i = 0; i < n; i++) {
        if (chosen - 1 == i) {
            printf("> ");
        } else {
            printf("  ");
        }
        printf("%s", menu[i]);
    }
}

void inputctgall(char *category) {
    int chosen = 1;
    system("cls");
    display(chosen, ctg, 6);
    while (1) {
        int ch = _getch();
        if (ch == 0 || ch == 224) {
            switch (_getch()) {
                case 72: //up
                    chosen = (chosen + 4) % 6 + 1;
                    break;
                case 80: //down
                    chosen = (chosen % 6) + 1;
                    break;
            }
        } else {
            switch(ch) {
                case '1':
                    chosen = 1;
                    break;
                case '2':
                    chosen = 2;
                    break;
                case '3':
                    chosen = 3;
                    break;
                case '4':
                    chosen = 4;
                    break;
                case '5':
                    chosen = 5;
                    break;
                case '6':
                    chosen = 6;
                    break;
                case '\r':
                    switch(chosen) {
                        case 1:
                            strcpy(category, "Semen");
                            break;
                        case 2:
                            strcpy(category, "Cat");
                            break;
                        case 3:
                            strcpy(category, "Keramik");
                            break;
                        case 4:
                            strcpy(category, "Sanitasi");
                            break;
                        case 5:
                            strcpy(category, "Elektronik");
                            break;
                        case 6:
                            strcpy(category, "Semua");
                            break;
                    }
                    return;
            }
        }
        system("cls");
        display(chosen, ctg, 6);
    }
}

void inputctg(char *category) {
    int chosen = 1;
    system("cls");
    display(chosen, ctg, 5);
    while (1) {
        int ch = _getch();
        if (ch == 0 || ch == 224) {
            switch (_getch()) {
                case 72: //up
                    chosen = (chosen + 3) % 5 + 1;
                    break;
                case 80: //down
                    chosen = (chosen % 5) + 1;
                    break;
            }
        } else {
            switch(ch) {
                case '1':
                    chosen = 1;
                    break;
                case '2':
                    chosen = 2;
                    break;
                case '3':
                    chosen = 3;
                    break;
                case '4':
                    chosen = 4;
                    break;
                case '5':
                    chosen = 5;
                    break;
                case '\r':
                    switch(chosen) {
                        case 1:
                            strcpy(category, "Semen");
                            break;
                        case 2:
                            strcpy(category, "Cat");
                            break;
                        case 3:
                            strcpy(category, "Keramik");
                            break;
                        case 4:
                            strcpy(category, "Sanitasi");
                            break;
                        case 5:
                            strcpy(category, "Elektronik");
                            break;
                    }
                    return;
            }
        }
        system("cls");
        display(chosen, ctg, 5);
    }
}

int editfile(char code, char ctgin[], char namein[], char descin[], int pricein, char target[]) {
    char category[26], name[51], desc[151], temp;
    int price;
    FILE *data = fopen(datafile, "r");
    FILE *edit = fopen("fptemp.txt", "w");

    int lines = 0, entered = 0, found = 0, klpkidx = 0;

        if (code == 'T' || code == 'U') {
            while(fscanf(data, "%25[^|]|%50[^|]|%150[^|]|%d%c",
                category, name, desc, &price, &temp) != EOF) {
                if (strcmp(name, namein) == 0 && !(code == 'U' && strcmp(name, target) == 0)) {
                    found = 1;
                }
            }
            if (found == 1) {
                fclose(data);
                fclose(edit);
                remove("fptemp.txt");
                return -1;
            }
        }
        fseek(data, 0, SEEK_SET);
        while(fscanf(data, "%25[^|]|%50[^|]|%150[^|]|%d%c",
            category, name, desc, &price, &temp) != EOF) {
            if (code == 'T') {
                while (klpkidx < 4 && strcmp(klpk[klpkidx], category) != 0) {
                    klpkidx++;
                    if (strcmp(klpk[klpkidx-1], ctgin) == 0 && entered == 0) {
                        fprintf(edit, "%s|%s|%s|%d\n", ctgin, namein, descin, pricein);
                        lines++;
                        entered = 1;
                    }
                }
            }
            if (code == 'U') {
                if (strcmp(ctgin, "(Sama seperti sebelumnya)") == 0) {
                    if (strcmp(target, name) == 0) {
                        strcpy(ctgin, category);
                        if (strcmp(namein, "(Sama seperti sebelumnya)") == 0) {
                            strcpy(namein, name);
                        }
                        if (strcmp(descin, "(Sama seperti sebelumnya)") == 0) {
                            strcpy(descin, desc);
                        }
                        if (pricein == -1) {
                            pricein = price;
                        }
                        fprintf(edit, "%s|%s|%s|%d\n", ctgin, namein, descin, pricein);
                        lines++;
                        entered = 1;
                        continue;
                    }
                } else {
                    if (found == 0) {
                        if (strcmp(target, name) == 0) {
                            if (strcmp(namein, "(Sama seperti sebelumnya)") == 0) {
                                strcpy(namein, name);
                            }
                            if (strcmp(descin, "(Sama seperti sebelumnya)") == 0) {
                                strcpy(descin, desc);
                            }
                            if (pricein == -1) {
                                pricein = price;
                            }
                            found = 1;
                            lines = 0;
                            fseek(data, 0, SEEK_SET);
                            fseek(edit, 0, SEEK_SET);
                            continue;
                        }
                    } else {
                        if (strcmp(target, name) == 0) {
                            lines++;
                            continue;
                        }
                        while (klpkidx < 4 && strcmp(klpk[klpkidx], category) != 0) {
                            klpkidx++;
                            if (strcmp(klpk[klpkidx-1], ctgin) == 0 && entered == 0) {
                                fprintf(edit, "%s|%s|%s|%d\n", ctgin, namein, descin, pricein);
                                lines++;
                                entered = 1;
                            }
                        }
                    }
                }
            }
            if (code == 'H' && strcmp(target, name) == 0 && strcmp(ctgin, category) == 0) {
                entered = 1;
                continue;
            }
            fprintf(edit, "%s|%s|%s|%d\n", category, name, desc, price);
            lines++;
        }
        if (entered == 0) {
            if (code == 'T' || (code == 'U' && found == 1)) {
                fprintf(edit, "%s|%s|%s|%d\n", ctgin, namein, descin, pricein);
                entered = 1;
            }
        }

        fclose(data);
        fclose(edit);
        remove(datafile);
        rename("fptemp.txt", datafile);
        setup();
        return entered;
}

void izintampil(char thisctg[26]) {
    FILE *data = fopen(datafile, "r");
    char ctgin[26], category[26], name[51], desc[151], temp;
    int price;

    if (strcmp(thisctg, "-") == 0) {
        inputctgall(ctgin);
    } else {
        strcpy(ctgin, thisctg);
    }
    system("cls");

    for (int i = 1; i <= totlen + 16; i++) {
        printf("=");
    }
    
    printf("\n| %-*s | %-*s | %-*s | %-*s | %-*s |\n", nolen, "No.", ctglen, "Kelompok", 
            namelen, "Nama", desclen, "Deskripsi", prclen, "Harga");
    printf("| ");
    for (int i = 1; i <= totlen; i++) {
        printf("-");
        if (i == nolen || i == ctglen + nolen || i == nolen + ctglen + namelen || i == totlen - prclen) {
            printf(" + ");
        }
    }
    printf(" |\n");
    int lines = 1;
    while(fscanf(data, "%25[^|]|%50[^|]|%150[^|]|%d%c",
            category, name, desc, &price, &temp) != EOF) {
        if (strcmp(ctgin, "Semua") == 0 || strcmp(ctgin, category) == 0) {
            printf("| %-*d | %-*s | %-*s | %-*s | %-*d |\n", nolen, lines, ctglen, category, 
            namelen, name, desclen, desc, prclen, price);
            lines++;
        } 
    }
    for (int i = 1; i <= totlen + 16; i++) {
        printf("=");
    }
    printf("\n\n");
    fclose(data);
}
void tambah() {
    system("cls");
    char temp, ctgin[26], namein[51], descin[151];
    int pricein, limit, valid, success, done = 0, done1 = 0, ch;

    while (1) {
        done = 0; done1 = 0; valid = 1;
        inputctg(ctgin);
        system("cls");
        printf("Kelompok: %s\nMasukkan nama: ", ctgin);
        limit = 1, valid = 1;
        for (int i = 0; i < 51; i++) {
            scanf("%c", &namein[i]);
            if (namein[i] == '|') {
                valid = 0;
            }
            if (namein[i] == '\n') {
                limit = 0;
                if (i == 0) {
                    valid = 0;
                } else {
                    namein[i] = '\0';
                }
                break;
            }
        }
        temp = '0';
        if (limit == 1) {
            while(temp != '\n') {
                scanf("%c", &temp);
            }
            namein[50] = '\0';
        }
        printf("Masukkan deskripsi: ");
        limit = 1;
        for (int i = 0; i < 151; i++) {
            scanf("%c", &descin[i]);
            if (descin[i] == '|') {
                valid = 0;
            }
            if (descin[i] == '\n') {
                limit = 0;
                if (i == 0) {
                    valid = 0;
                } else {
                    descin[i] = '\0';
                }
                break;
            }
        }
        temp = '0';
        if (limit == 1) {
            while(temp != '\n') {
                scanf("%c", &temp);
            }
            descin[150] = '\0';
        }
        printf("Masukkan harga: ");
        if (scanf("%d", &pricein) != 1 || pricein < 0) {
            valid = 0;
        }
        temp = '0';
        while(temp != '\n') {
            scanf("%c", &temp);
        }

        printf("\nTambahkan produk? Pilih Y untuk mengkonfirmasi atau N untuk membatalkan dan kembali ke main menu.\n");
        while (done1 == 0) {
            ch = _getch();
            if (ch == 'N' || ch == 'n') {
                system("cls");
                display(1, mainmenu, 5);
                return;
            } else if (ch == 'Y' || ch == 'y') {
                done1 = 1;
                if (valid == 1) {
                    success = editfile('T', ctgin, namein, descin, pricein, "-");
                    if (success == 1) {
                        printf("\nBerhasil ditambahkan.\nTekan B untuk menambah lagi atau M untuk kembali ke main menu.\n");
                    } else {
                        printf("\nProduk dengan nama yang sama sudah ada dalam menu.\nTekan B untuk menambah lagi atau M untuk kembali ke main menu.\n");
                    }
                } else {
                    printf("\nInput tidak valid, produk gagal ditambahkan.\n\nInput yang valid:\n1) Nama dan deskripsi tidak kosong dan tidak mengandung karakter '|',\n");
                    printf("2) Harga berupa bilangan positif.\n\nTekan B untuk menambah lagi atau M untuk kembali ke main menu.\n");
                }

                while (done == 0) {
                    ch = _getch();
                    if (ch == 'M' || ch == 'm') {
                        system("cls");
                        display(1, mainmenu, 5);
                        done = 1;
                    } else if (ch == 'B' || ch == 'b') {
                        done = -1;
                    }
                }
            }
        }
        if (done == -1) {
            continue;
        } else {
            break;
        } 
    }

    return;
}
void ubah() {
    system("cls");
    char ctgin[26], namein[51], descin[151], target[51], ctgtarg[26], temp;
    int pricein, limit, success, ch, done = 0, valid = 0;

    while (1) {
        done = 0; valid = 1;
        strcpy(ctgin, "(Sama seperti sebelumnya)");
        strcpy(namein, "(Sama seperti sebelumnya)");
        strcpy(descin, "(Sama seperti sebelumnya)");
        pricein = -1;
        inputctg(ctgtarg);
        system("cls");
        izintampil(ctgtarg);

        printf("Kelompok: %s\nMasukkan nama produk yang ingin diubah: ", ctgtarg);
        limit = 1;
        for (int i = 0; i < 51; i++) {
            scanf("%c", &target[i]);
            if (target[i] == '|') {
                valid = 0;
            }
            if (target[i] == '\n') {
                limit = 0;
                if (i == 0) {
                    valid = 0;
                } else {
                    target[i] = '\0';
                }
                break;
            }
        }
        temp = '0';
        if (limit == 1) {
            while(temp != '\n') {
                scanf("%c", &temp);
            }
            target[50] = '\0';
        }
        if (valid == 0) {
            printf("\nNama tidak boleh kosong dan tidak mengandung karakter '|',\n");
            printf("Tekan B untuk mengubah lagi atau M untuk kembali ke main menu.\n");
            while (done == 0) {
                ch = _getch();
                if (ch == 'M' || ch == 'm') {
                    system("cls");
                    display(2, mainmenu, 5);
                    done = 1;
                } else if (ch == 'B' || ch == 'b') {
                    done = -1;
                }
            }
            if (done == -1) {
                continue;
            } else {
                break;
            }
        }

        int chosen = 1;
        system("cls");
        izintampil(ctgtarg);
        printf("Nama produk yang diubah: %s\n\n", target);
        display(chosen, col, 4);
        while (1) {
            valid = 1, done = 0;
            int ch = _getch();
            if (ch == 0 || ch == 224) {
                switch (_getch()) {
                    case 72: //up
                        chosen = (chosen + 2) % 4 + 1;
                        break;
                    case 80: //down
                        chosen = (chosen % 4) + 1;
                        break;
                }
            } else {
                switch(ch) {
                    case 'K':
                    case 'k':
                        chosen = 1;
                        break;
                    case 'N':
                    case 'n':
                        chosen = 2;
                        break;
                    case 'D':
                    case 'd':
                        chosen = 3;
                        break;
                    case 'H':
                    case 'h':
                        chosen = 4;
                        break;
                    case '\r':
                        switch(chosen) {
                            case 1:
                                system("cls");
                                inputctg(ctgin);
                                break;
                            case 2:
                                system("cls");
                                printf("Masukkan Nama baru: ");
                                limit = 1;
                                for (int i = 0; i < 51; i++) {
                                    scanf("%c", &namein[i]);
                                    if (namein[i] == '|') {
                                        valid = 0;
                                    }
                                    if (namein[i] == '\n') {
                                        limit = 0;
                                        if (i == 0) {
                                            valid = 0;
                                        } else {
                                            namein[i] = '\0';
                                        }
                                        break;
                                    }
                                }
                                temp = '0';
                                if (limit == 1) {
                                    while(temp != '\n') {
                                        scanf("%c", &temp);
                                    }
                                    namein[50] = '\0';
                                }
                                if (valid == 0) {
                                    printf("\nNama tidak boleh kosong dan tidak mengandung karakter '|',\n");
                                    printf("\nTekan tombol apa saja untuk melanjutkan.\n");
                                    ch = _getch();
                                    strcpy(namein, "(Sama seperti sebelumnya)");
                                }
                                break;
                            case 3:
                                system("cls");
                                printf("Masukkan Deskripsi baru: ");
                                limit = 1;
                                for (int i = 0; i < 151; i++) {
                                    scanf("%c", &descin[i]);
                                    if (descin[i] == '|') {
                                        valid = 0;
                                    }
                                    if (descin[i] == '\n') {
                                        limit = 0;
                                        if (i == 0) {
                                            valid = 0;
                                        } else {
                                            descin[i] = '\0';
                                        }
                                        break;
                                    }
                                }
                                temp = '0';
                                if (limit == 1) {
                                    while(temp != '\n') {
                                        scanf("%c", &temp);
                                    }
                                    descin[150] = '\0';
                                }
                                if (valid == 0) {
                                    printf("\nDeskripsi tidak boleh kosong dan tidak mengandung karakter '|',\n");
                                    printf("\nTekan tombol apa saja untuk melanjutkan.\n");
                                    ch = _getch();
                                    strcpy(descin, "(Sama seperti sebelumnya)");
                                }
                                break;
                            case 4:
                                system("cls");
                                printf("Masukkan Harga baru: ");
                                if (scanf("%d", &pricein) != 1 || pricein < 0) {
                                    valid = 0;
                                }
                                temp = '0';
                                while(temp != '\n') {
                                    scanf("%c", &temp);
                                }
                                if (valid == 0) {
                                    printf("\nHarga harus berupa bilangan positif.\n\nTekan tombol apa saja untuk melanjutkan.\n");
                                    ch = _getch();
                                    pricein = -1;
                                }
                                break;
                        }
                        system("cls");
                        izintampil(ctgtarg);
                        printf("Nama produk yang diubah: %s\n", target);
                        printf("Data baru:\nKelompok: %s\nNama: %s\nDeskripsi: %s\nHarga: ", ctgin, namein, descin);
                        if (pricein == -1) {
                            printf("(Sama seperti sebelumnya)\n");
                        } else {
                            printf("%d\n", pricein);
                        }
                        printf("\nFinalisasi perubahan?\nTekan Y untuk mengkonfirmasi atau N untuk mengubah atribut lain\n");
                        while (done == 0) {
                            ch = _getch();
                            if (ch == 'Y' || ch == 'y') {
                                done = 1;
                            } else if (ch == 'N' || ch == 'n') {
                                done = -1;
                            }
                        }
                        break;
                }
            }
            if (done == 1) {
                break;
            } else {
                system("cls");
                izintampil(ctgtarg);
                printf("Nama produk yang diubah: %s\n\n", target);
                display(chosen, col, 4);
                continue;
            }
        }
        success = editfile('U', ctgin, namein, descin, pricein, target);
        system("cls");
        izintampil(ctgtarg);
        printf("Nama produk yang diubah: %s\n\n", target);
        if (success == 1) {
            printf("Berhasil diubah.\nTekan B untuk mengubah lagi atau M untuk kembali ke main menu.\n");
        } else if (success == 0) {
            printf("Produk tidak ditemukan.\nTekan B untuk mengubah lagi atau M untuk kembali ke main menu.\n");
        } else {
            printf("\nProduk dengan nama yang sama sudah ada dalam menu.\nTekan B untuk mengubah lagi atau M untuk kembali ke main menu.\n");
        }

        done = 0;
        while (done == 0) {
            ch = _getch();
            if (ch == 'M' || ch == 'm') {
                system("cls");
                display(2, mainmenu, 5);
                done = 1;
            } else if (ch == 'B' || ch == 'b') {
                done = -1;
            }
        }
        if (done == -1) {
            continue;
        } else {
            break;
        }
    }
}
void hapus() {
    system("cls");
    char ctgtarg[26], target[51], temp;
    int limit, success = 0, done = 0, ch, valid = 1;

    while (1) {
        done = 0; valid = 1; success = 0;
        inputctg(ctgtarg);
        system("cls");
        izintampil(ctgtarg);
        printf("Kelompok: %s\nMasukkan nama produk yang ingin dihapus: ", ctgtarg);
        limit = 1;
        for (int i = 0; i < 51; i++) {
            scanf("%c", &target[i]);
            if (target[i] == '|') {
                valid = 0;
            }
            if (target[i] == '\n') {
                limit = 0;
                if (i == 0) {
                    valid = 0;
                } else {
                    target[i] = '\0';
                }
                break;
            }
        }
        temp = '0';
        if (limit == 1) {
            while(temp != '\n') {
                scanf("%c", &temp);
            }
            target[50] = '\0';
        }
        if (valid == 0) {
            printf("\nNama tidak boleh kosong dan tidak mengandung karakter '|',\n");
            printf("Tekan B untuk menghapus lagi atau M untuk kembali ke main menu.\n");
            while (done == 0) {
                ch = _getch();
                if (ch == 'M' || ch == 'm') {
                    system("cls");
                    display(3, mainmenu, 5);
                    done = 1;
                } else if (ch == 'B' || ch == 'b') {
                    done = -1;
                }
            }
            if (done == -1) {
                continue;
            } else {
                break;
            }
        }

        printf("\nYakin untuk menghapus?\nTekan Y untuk mengkonfirmasi atau N untuk membatalkan.\n");

        while (done == 0) {
            ch = _getch();
            if (ch == 'N' || ch == 'n') {
                done = 1;
            } else if (ch == 'Y' || ch == 'y') {
                success = editfile('H', ctgtarg, "-", "-", -1, target);
                break;
            }
        }
        if (done == 1) {
            continue;
        }

        system("cls");
        izintampil(ctgtarg);
        printf("Nama produk yang dihapus: %s\n\n", target);
        if (success == 1) {
            printf("Berhasil dihapus.\nTekan B untuk menghapus lagi atau M untuk kembali ke main menu.\n");
        } else {
            printf("Produk tidak ditemukan.\nTekan B untuk menghapus lagi atau M untuk kembali ke main menu.\n");
        }

        done = 0;
        while (done == 0) {
            ch = _getch();
            if (ch == 'M' || ch == 'm') {
                system("cls");
                display(3, mainmenu, 5);
                done = 1;
            } else if (ch == 'B' || ch == 'b') {
                done = -1;
            }
        }
        if (done == -1) {
            continue;
        } else {
            break;
        }
    }
}

int main() {
    int chosen = 1, out = 0, openfile, ch, done = 0;
    openfile = setup();
    if (openfile == -1) {
        printmain();
        printf("File data tidak ditemukan. Tekan tombol apa saja untuk keluar dari program.\n");
        _getch();
        system("cls");
        for (int i = 0; i < 48; i++) {
            printf("%s\n", exitpic[i]);
        }
        printf("\nTerima kasih telah menggunakan program, stay safe!\nTekan tombol apa saja untuk melanjutkan.\n");
        _getch();
        return -1;
    }
    system("cls");
    display(chosen, mainmenu, 5);
    while (1) {
        done = 0;
        ch = _getch();
        if (ch == 0 || ch == 224) {
            switch (_getch()) {
                case 72: //up
                    chosen = (chosen + 3) % 5 + 1;
                    break;
                case 80: //down
                    chosen = (chosen % 5) + 1;
                    break;
            }
        } else {
            switch(ch) {
                case 'T':
                case 't':
                    chosen = 1;
                    break;
                case 'U':
                case 'u':
                    chosen = 2;
                    break;
                case 'H':
                case 'h':
                    chosen = 3;
                    break;
                case 'L':
                case 'l':
                    chosen = 4;
                    break;
                case 'K':
                case 'k':
                    chosen = 5;
                    break;
                case '\r':
                    switch(chosen) {
                        case 1:
                            tambah();
                            break;
                        case 2:
                            ubah();
                            break;
                        case 3:
                            hapus();
                            break;
                        case 4:
                            izintampil("-");
                            printf("Tekan M untuk kembali ke main menu.\n");
                            while (done == 0) {
                                ch = _getch();
                                if (ch == 'M' || ch == 'm') {
                                    system("cls");
                                    display(4, mainmenu, 5);
                                    done = 1;
                                }
                            }
                            break;
                        case 5:
                            out = 1;
                            break;
                    }
                    break;
            }
        }
        system("cls");
        display(chosen, mainmenu, 5);
        if (out == 1) {
            system("cls");
            for (int i = 0; i < 48; i++) {
                printf("%s\n", exitpic[i]);
            }
            printf("\nTerima kasih telah menggunakan program, stay safe!\nTekan tombol apa saja untuk melanjutkan.\n");
            _getch();
            break;
        }
    }
    return 0;
}