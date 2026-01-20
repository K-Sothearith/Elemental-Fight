#include <stdio.h>
#include <stdbool.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <time.h>

#define MONSTER_COUNT 6
#define BOSS_COUNT 4
#define HEAL_AMOUNT 5
#define SMALL_HEAL_COST 3
#define REVIVAL_GEM_COST 3
#define EVOLVE_STONE_COST 5
#define CRITICAL_DAMAGE_BONUS 7
#define WEAK_DAMAGE_PENALTY 3
#define SAME_ELEMENT_DAMAGE 5

typedef struct {
    char name[10];
    char type[10];
    int level;
    int min_attack;
    int max_attack;
    int max_hp;
    int hp;
} Monster;

typedef struct {
    char type[10];
    int level;
    int min_attack;
    int max_attack;
    int hp;
} Boss;

int currentLevel = 1;
int gold = 5;
int evolveStone = 0;
int revivalGem = 0;
int turnCount = 1;

void welcomeMenu () {
    printf("\n\033[1m=== Welcome to Elemental Fight ===\033[0m\n");
    printf("-----------------------------------\n");
}

bool displayMenu() {
    char menuInteract;
    if (currentLevel > 1) {
        printf("Congratulations on finishing level %d!!\n", currentLevel - 1);
    }
    printf("Press 'S' to start level %d\nPress 'E' to Exit\n : ", currentLevel);
    scanf(" %c", &menuInteract);
    menuInteract = toupper(menuInteract);
    if (menuInteract == 'S')
        return true;
    else if (menuInteract == 'E') {
        printf("\033[1mGame Exited!!\033[0m\n");
        return false;
    } else {
        printf("\n\033[1mInvalid input.\033[0m\n\n");
        displayMenu();
    }
}

void GoldProvision() {
    gold += 2;
    printf("You gained 2 gold from the critical hit!\n");
}

void shop(Monster m[], int *goldPtr, int *evolveStonePtr, int *revivalGemPtr) {
    char input[3];
    bool inShop = true;
    while (inShop) {
        printf("\n\033[1m=== SHOP MENU ===\033[0m\n\n");
        printf("\033[1mGold : %d\033[0m\n\n", *goldPtr);
        printf ("\033[1m%-3s | %-55s | %-7s\033[0m\n", "No.", "Item and Description", "Price");
        printf ("---------------------------------------------------------------------------\n");
        printf ("%-3s | %-55s | %-7s\n", " 1 ", "Small Heal (+5 HP to all allies)", "3 Golds");
        printf ("%-3s | %-55s | %-7s\n", " 2 ", "Revival Gem (Revive the defeated Monster)", "3 Golds");
        printf ("%-3s | %-55s | %-7s\n", " 3 ", "Evolution Stone (Level up a monster to the next level)", "5 Golds");
        printf("%-3s | %-55s | %-7s\n", "SE", "Exit Shop", " ");
        printf("\nChoose an option : ");
        scanf(" %2s", input);
        for (int i = 0; i < strlen(input); i++) input[i] = toupper(input[i]);

        if (strcmp(input, "1") == 0) {
            if (*goldPtr >= SMALL_HEAL_COST) {
                for (int i = 0; i < MONSTER_COUNT; i++) {
                    m[i].hp += HEAL_AMOUNT;
                    if (m[i].hp > m[i].max_hp) {
                        m[i].hp = m[i].max_hp;
                    }
                }
                *goldPtr -= SMALL_HEAL_COST;
                printf("\n\033[1mAll monsters healed by %d HP!!\033[0m\n", HEAL_AMOUNT);
            } else {
                printf("\n\033[1mNot enough gold!!\033[0m\n");
            }
        } else if (strcmp(input, "2") == 0) {
            if (*goldPtr >= REVIVAL_GEM_COST) {
                *revivalGemPtr += 1;
                *goldPtr -= REVIVAL_GEM_COST;
                printf("\n\033[1mA Revival Gem has been added to inventory\033[0m\n");
            } else {
                printf("\n\033[1mNot enough gold!!\033[0m\n");
            }
        } else if (strcmp(input, "3") == 0) {
            if (*goldPtr >= EVOLVE_STONE_COST) {
                *evolveStonePtr += 1;
                *goldPtr -= EVOLVE_STONE_COST;
                printf("\n\033[1mAn Evolution Stone has been added to inventory\033[0m\n");
            } else {
                printf("\n\033[1mNot enough gold!!!\033[0m\n");
            }
        } else if (strcmp(input, "SE") == 0) {
            inShop = false;
        } else {
            printf("\n\033[1mInvalid choice\033[0m\n");
        }
    }
}

void levelUp(Monster m[], int *evolveStonePtr) {
    char input[3];
    bool upgrading = true;
    printf("\n\033[1m=== Evolution Sanctuary ===\033[0m");
    while (upgrading) {
        printf("\n\n\033[1mEvolution Stones Available : %d\033[0m\n\n", *evolveStonePtr);
        printf ("\033[1m%-3s | %-10s | %-7s\033[0m\n", "No.", "Monster", "Level");
        printf ("---------------------------------\n");
        for (int i = 0; i < MONSTER_COUNT; i++) {
            printf ("%-3d | %-10s | %-7d\n",
                i + 1,
                m[i].name,
                m[i].level);
        }
        printf("SU  | Exit Evolution Sanctuary\n");
        printf("\nChoose a monster to upgrade (1-%d)\nEnter SU to Exit\n > ", MONSTER_COUNT);
        scanf(" %2s", input);
        for (int i = 0; i < strlen(input); i++) input[i] = toupper(input[i]);

        if (strcmp(input, "SU") == 0) {
            upgrading = false;
        } else {
            int choice = atoi(input);
            if (choice >= 1 && choice <= MONSTER_COUNT) {
                if (*evolveStonePtr > 0) {
                    Monster *selectedMonster = &m[choice - 1];
                    selectedMonster->level += 1;
                    selectedMonster->min_attack += 5;
                    selectedMonster->max_attack += 5;
                    selectedMonster->max_hp += 5;
                    selectedMonster->hp += 5;
                    *evolveStonePtr -= 1;
                    printf("\n\033[1m%s leveled up to level %d!!\033[0m", 
                        selectedMonster->name, selectedMonster->level);
                } else {
                    printf("\n\033[1mNot enough Evolution Stones!!\033[0m");
                }
            } else {
                printf("\n\033[1mInvalid Choice!!\033[0m");
            }
        }
    }
}

void Revival(Monster m[], int *revivalGemPtr) {
    printf("\n\033[1m=== Revival Sanctuary ===\033[0m\n\n");
    printf("\033[1mRevival Gems Available: %d\033[0m\n\n", *revivalGemPtr);
    printf("\033[1mDefeated Monsters :\033[0m\n");
    int defeatedCount = 0;
    for (int i = 0; i < MONSTER_COUNT; i++) {
        if (m[i].hp <= 0) {
            defeatedCount++;
            printf("%d. %s (DEFEATED)\n", i + 1, m[i].name);
        }
    }
    if (defeatedCount == 0) {
        printf("\033[1mNo monsters to revive!!\033[0m\n");
        return;
    }
    printf("\nEnter the number of the monster to revive (or 0 to exit): ");
    int choice;
    if (scanf("%d", &choice) != 1) {
        printf("\n\033[1mInvalid input. Please enter a number.\033[0m\n");
        while (getchar() != '\n');
        return;
    }
    if (choice == 0) {
        printf("\n\033[1mExiting Revival Sanctuary\033[0m\n");
        return;
    }
    if (choice >= 1 && choice <= MONSTER_COUNT) {
        Monster *selectedMonster = &m[choice - 1];
        if (selectedMonster->hp <= 0) {
            if (*revivalGemPtr > 0) {
                selectedMonster->hp = 20;
                *revivalGemPtr -= 1;
                printf("\n\033[1m%s has been revived with %d HP!!\033[0m\n", 
                    selectedMonster->name, selectedMonster->hp);
            } else {
                printf("\n\033[1mYou don't have enough Revival Gems!!\033[0m\n");
            }
        } else {
            printf("\n\033[1m%s is not defeated. No need to revive\033[0m\n", selectedMonster->name);
        }
    } else {
        printf("\n\033[1mInvalid monster selection!!\033[0m\n");
    }
}

bool displaySubMenu(Monster m[], Boss b[]) {
    char subMenuInteract[3];
    bool preparing = true;

    while (preparing) {
        printf("\n\033[1m== Level %d ==\033[0m\n", currentLevel);
        printf("-----------------------------------\n");
        printf("\n\033[1mPreparation Phase\033[0m\n");
        printf("*****************\n");
        printf("Gold = %d\n", gold);
        printf("Evolution Stone = %d\n", evolveStone);
        printf("Revival Gem = %d\n\n", revivalGem);
        printf("\033[1mAllies\033[0m : \n");
        printf ("\033[1m%-10s | %-8s | %-6s | %-11s | %-9s\033[0m\n", 
            "Monster", "Type", "Level", "Current HP", "Attack");
        printf ("----------------------------------------------------\n");
        for (int i = 0; i < MONSTER_COUNT; i++) {
            printf ("%-10s | %-8s | %-6d | %-11d | %-1d - %-2d\n", 
                m[i].name,
                m[i].type,
                m[i].level,
                m[i].hp,
                m[i].min_attack,
                m[i].max_attack);
        }
        printf("\n\033[1mEnemy : Boss\033[0m\n");
        printf ("\033[1m%-8s | %-6s | %-11s | %-9s\033[0m\n", "Type", "Level", "Current HP", "Attack");
        printf ("----------------------------------------------------\n");
        printf ("%-8s | %-6d | %-11d | %-1d - %-2d\n", 
            b[currentLevel-1].type,
            b[currentLevel-1].level,
            b[currentLevel-1].hp,
            b[currentLevel-1].min_attack,
            b[currentLevel-1].max_attack);
        printf ("\n");
        printf("_ Press 'SH' to go to shop\n");
        printf ("_ Press 'U' to level up a monster\n");
        printf ("_ Press 'R' to revive a monster\n");
        printf ("_ Press 'F' to start the battle\n > ");
        scanf(" %2s", subMenuInteract);
        for (int i = 0; i < strlen(subMenuInteract); i++) {
            subMenuInteract[i] = toupper(subMenuInteract[i]);
        }

        if (strcmp(subMenuInteract, "SH") == 0) {
            shop(m, &gold, &evolveStone, &revivalGem);
        } else if (strcmp(subMenuInteract, "U") == 0) {
            levelUp(m, &evolveStone);
        } else if (strcmp(subMenuInteract, "R") == 0) {
            Revival(m, &revivalGem);
        } else if (strcmp(subMenuInteract, "F") == 0) {
            preparing = false;
            return true;
        } else {
            printf("\n\033[1mInvalid choice. Please try again\033[0m\n");
        }
    }
    return false;
}

int getRandomInRange(int min, int max) {
    if (min > max) return min;
    return min + rand() % (max - min + 1);
}

int default_attack(Monster x) {
    return getRandomInRange(x.min_attack, x.max_attack);
}

int sup_element_atk(Monster x, Boss y) {
    return getRandomInRange(x.min_attack + CRITICAL_DAMAGE_BONUS, x.max_attack + CRITICAL_DAMAGE_BONUS);
}

int inf_element_atk(Monster x) {
    return getRandomInRange(x.min_attack - WEAK_DAMAGE_PENALTY, x.min_attack - WEAK_DAMAGE_PENALTY);
}

int boss_default_attack(Boss y) {
    return getRandomInRange(y.min_attack, y.max_attack);
}

int boss_sup_elem_atk(Monster x, Boss y) {
    return getRandomInRange(y.min_attack + CRITICAL_DAMAGE_BONUS, y.max_attack + CRITICAL_DAMAGE_BONUS);
}

int boss_inf_elem_atk(Boss y) {
    return getRandomInRange(y.min_attack - WEAK_DAMAGE_PENALTY, y.min_attack - WEAK_DAMAGE_PENALTY);
}

void bossEleSwitch (Boss *b) {
    int elementRoll = getRandomInRange(1, 6);
    if (elementRoll == 1) {
        if (strcmp(b->type, "Fire") != 0) {
            strcpy (b->type, "Fire");
            printf ("\nThe boss has resonated with a new element, Fire\n\n");
        }
    } else if (elementRoll == 2) {
        if (strcmp(b->type, "Water") != 0) {
            strcpy (b->type, "Water");
            printf ("\nThe boss has resonated with a new element, Water\n\n");
        }
    } else if (elementRoll == 3) {
        if (strcmp(b->type, "Grass") != 0) {
            strcpy (b->type, "Grass");
            printf ("\nThe boss has resonated with a new element, Grass\n\n");
        }
    } else if (elementRoll == 4) {
        if (strcmp(b->type, "Electric") != 0) {
            strcpy (b->type, "Electric");
            printf ("\nThe boss has resonated with a new element, Electric\n\n");
        }
    } else if (elementRoll == 5) {
        if (strcmp(b->type, "Ice") != 0) {
            strcpy (b->type, "Ice");
            printf ("\nThe boss has resonated with a new element, Ice\n\n");
        }
    } else if (elementRoll == 6) {
        if (strcmp(b->type, "Ground") != 0) {
            strcpy (b->type, "Ground");
            printf ("\nThe boss has resonated with a new element, Ground\n\n");
        }
    }
}

void elementalReaction(Monster *x, Boss *y) {
    int damage = 0;
    const char* bossType = y->type;
    const char* monsterType = x->type;

    if (strcmp(bossType, "Fire") == 0) {
        if (strcmp(monsterType, "Water") == 0 || strcmp(monsterType, "Ground") == 0) {
            damage = sup_element_atk(*x, *y);
            printf("%s attacked the boss with a critical hit, dealing %d damage\n", x->name, damage);
            GoldProvision();
        } else if (strcmp(monsterType, "Grass") == 0 || strcmp(monsterType, "Ice") == 0) {
            damage = inf_element_atk(*x);
            printf("%s attacked the boss with a weak hit, dealing %d damage\n", x->name, damage);
        } else if (strcmp(monsterType, "Electric") == 0) {
            damage = default_attack(*x);
            printf("%s attacked the boss, dealing %d damage\n", x->name, damage);
        } else if (strcmp(monsterType, "Fire") == 0) {
            damage = default_attack(*x) - SAME_ELEMENT_DAMAGE;
            if (damage < 0) damage = 0;
            printf("%s attacked the boss with the same elemental type, dealing %d damage\n", x->name, damage);
        }
    }
    else if (strcmp(bossType, "Water") == 0) {
        if (strcmp(monsterType, "Grass") == 0 || strcmp(monsterType, "Electric") == 0) {
            damage = sup_element_atk(*x, *y);
            printf("%s attacked the boss with a critical hit, dealing %d damage\n", x->name, damage);
            GoldProvision();
        } else if (strcmp(monsterType, "Fire") == 0 || strcmp(monsterType, "Ground") == 0) {
            damage = inf_element_atk(*x);
            printf("%s attacked the boss with a weak hit, dealing %d damage\n", x->name, damage);
        } else if (strcmp(monsterType, "Ice") == 0) {
            damage = default_attack(*x);
            printf("%s attacked the boss, dealing %d damage\n", x->name, damage);
        } else if (strcmp(monsterType, "Water") == 0) {
            damage = default_attack(*x) - SAME_ELEMENT_DAMAGE;
            if (damage < 0) damage = 0;
            printf("%s attacked the boss with the same elemental type, dealing %d damage\n", x->name, damage);
        }
    }
    else if (strcmp(bossType, "Grass") == 0) {
        if (strcmp(monsterType, "Fire") == 0 || strcmp(monsterType, "Ice") == 0) {
            damage = sup_element_atk(*x, *y);
            printf("%s attacked the boss with a critical hit, dealing %d damage\n", x->name, damage);
            GoldProvision();
        } else if (strcmp(monsterType, "Water") == 0 || strcmp(monsterType, "Ground") == 0) {
            damage = inf_element_atk(*x);
            printf("%s attacked the boss with a weak hit, dealing %d damage\n", x->name, damage);
        } else if (strcmp(monsterType, "Electric") == 0) {
            damage = default_attack(*x);
            printf("%s attacked the boss, dealing %d damage\n", x->name, damage);
        } else if (strcmp(monsterType, "Grass") == 0) {
            damage = default_attack(*x) - SAME_ELEMENT_DAMAGE;
            if (damage < 0) damage = 0;
            printf("%s attacked the boss with the same elemental type, dealing %d damage\n", x->name, damage);
        }
    }
    else if (strcmp(bossType, "Electric") == 0) {
        if (strcmp(monsterType, "Ground") == 0) {
            damage = sup_element_atk(*x, *y);
            printf("%s attacked the boss with a critical hit, dealing %d damage\n", x->name, damage);
            GoldProvision();
        } else if (strcmp(monsterType, "Water") == 0) {
            damage = inf_element_atk(*x);
            printf("%s attacked the boss with a weak hit, dealing %d damage\n", x->name, damage);
        } else if (strcmp(monsterType, "Fire") == 0 || strcmp(monsterType, "Grass") == 0 || strcmp(monsterType, "Ice") == 0) {
            damage = default_attack(*x);
            printf("%s attacked the boss, dealing %d damage\n", x->name, damage);
        } else if (strcmp(monsterType, "Electric") == 0) {
            damage = default_attack(*x) - SAME_ELEMENT_DAMAGE;
            if (damage < 0) damage = 0;
            printf("%s attacked the boss with the same elemental type, dealing %d damage\n", x->name, damage);
        }
    }
    else if (strcmp(bossType, "Ice") == 0) {
        if (strcmp(monsterType, "Fire") == 0) {
            damage = sup_element_atk(*x, *y);
            printf("%s attacked the boss with a critical hit, dealing %d damage\n", x->name, damage);
            GoldProvision();
        } else if (strcmp(monsterType, "Grass") == 0) {
            damage = inf_element_atk(*x);
            printf("%s attacked the boss with a weak hit, dealing %d damage\n", x->name, damage);
        } else if (strcmp(monsterType, "Water") == 0 || strcmp(monsterType, "Electric") == 0 || strcmp(monsterType, "Ground") == 0) {
            damage = default_attack(*x);
            printf("%s attacked the boss, dealing %d damage\n", x->name, damage);
        } else if (strcmp(monsterType, "Ice") == 0) {
            damage = default_attack(*x) - SAME_ELEMENT_DAMAGE;
            if (damage < 0) damage = 0;
            printf("%s attacked the boss with the same elemental type, dealing %d damage\n", x->name, damage);
        }
    }
    else if (strcmp(bossType, "Ground") == 0) {
        if (strcmp(monsterType, "Water") == 0 || strcmp(monsterType, "Grass") == 0) {
            damage = sup_element_atk(*x, *y);
            printf("%s attacked the boss with a critical hit, dealing %d damage\n", x->name, damage);
            GoldProvision();
        } else if (strcmp(monsterType, "Fire") == 0 || strcmp(monsterType, "Electric") == 0) {
            damage = inf_element_atk(*x);
            printf("%s attacked the boss with a weak hit, dealing %d damage\n", x->name, damage);
        } else if (strcmp(monsterType, "Ice") == 0) {
            damage = default_attack(*x);
            printf("%s attacked the boss, dealing %d damage\n", x->name, damage);
        } else if (strcmp(monsterType, "Ground") == 0) {
            damage = default_attack(*x) - SAME_ELEMENT_DAMAGE;
            if (damage < 0) damage = 0;
            printf("%s attacked the boss with the same elemental type, dealing %d damage\n", x->name, damage);
        }
    }
    y->hp -= damage;
    if (y->hp < 0) {
        y->hp = 0;
    }
}

void bossElementalReact(Monster *x, Boss *y) {
    int damage = 0;
    const char* monsterType = x->type;
    const char* bossType = y->type;

    if (strcmp(monsterType, "Fire") == 0) {
        if (strcmp(bossType, "Water") == 0 || strcmp(bossType, "Ground") == 0) {
            damage = boss_sup_elem_atk(*x, *y);
            printf("\nThe boss attacked the monster with a critical hit, dealing %d damage\n", damage);
        } else if (strcmp(bossType, "Grass") == 0 || strcmp(bossType, "Ice") == 0) {
            damage = boss_inf_elem_atk(*y);
            printf("\nThe boss attacked the monster with a weak hit, dealing %d damage\n", damage);
        } else if (strcmp(bossType, "Electric") == 0) {
            damage = boss_default_attack(*y);
            printf("\nThe boss attacked the monster, dealing %d damage\n", damage);
        } else if (strcmp(bossType, "Fire") == 0) {
            damage = boss_default_attack(*y) - SAME_ELEMENT_DAMAGE;
            if (damage < 0) damage = 0;
            printf("\nThe boss attacked the monster with the same elemental type, dealing %d damage\n", damage);
        }
    }
    else if (strcmp(monsterType, "Water") == 0) {
        if (strcmp(bossType, "Grass") == 0 || strcmp(bossType, "Electric") == 0) {
            damage = boss_sup_elem_atk(*x, *y);
            printf("\nThe boss attacked the monster with a critical hit, dealing %d damage\n", damage);
        } else if (strcmp(bossType, "Fire") == 0 || strcmp(bossType, "Ground") == 0) {
            damage = boss_inf_elem_atk(*y);
            printf("\nThe boss attacked the monster with a weak hit, dealing %d damage\n", damage);
        } else if (strcmp(bossType, "Ice") == 0) {
            damage = boss_default_attack(*y);
            printf("\nThe boss attacked the monster, dealing %d damage\n", damage);
        } else if (strcmp(bossType, "Water") == 0) {
            damage = boss_default_attack(*y) - SAME_ELEMENT_DAMAGE;
            if (damage < 0) damage = 0;
            printf("\nThe boss attacked the monster with the same elemental type, dealing %d damage\n", damage);
        }
    }
    else if (strcmp(monsterType, "Grass") == 0) {
        if (strcmp(bossType, "Fire") == 0 || strcmp(bossType, "Ice") == 0) {
            damage = boss_sup_elem_atk(*x, *y);
            printf("\nThe boss attacked the monster with a critical hit, dealing %d damage\n", damage);
        } else if (strcmp(bossType, "Water") == 0 || strcmp(bossType, "Ground") == 0) {
            damage = boss_inf_elem_atk(*y);
            printf("\nThe boss attacked the monster with a weak hit, dealing %d damage\n", damage);
        } else if (strcmp(bossType, "Electric") == 0) {
            damage = boss_default_attack(*y);
            printf("\nThe boss attacked the monster, dealing %d damage\n", damage);
        } else if (strcmp(bossType, "Grass") == 0) {
            damage = boss_default_attack(*y) - SAME_ELEMENT_DAMAGE;
            if (damage < 0) damage = 0;
            printf("\nThe boss attacked the monster with the same elemental type, dealing %d damage\n", damage);
        }
    }
    else if (strcmp(monsterType, "Electric") == 0) {
        if (strcmp(bossType, "Ground") == 0) {
            damage = boss_sup_elem_atk(*x, *y);
            printf("\nThe boss attacked the monster with a critical hit, dealing %d damage\n", damage);
        } else if (strcmp(bossType, "Water") == 0) {
            damage = boss_inf_elem_atk(*y);
            printf("\nThe boss attacked the monster with a weak hit, dealing %d damage\n", damage);
        } else if (strcmp(bossType, "Fire") == 0 || strcmp(bossType, "Grass") == 0 || strcmp(bossType, "Ice") == 0) {
            damage = boss_default_attack(*y);
            printf("\nThe boss attacked the monster, dealing %d damage\n", damage);
        } else if (strcmp(bossType, "Electric") == 0) {
            damage = boss_default_attack(*y) - SAME_ELEMENT_DAMAGE;
            if (damage < 0) damage = 0;
            printf("\nThe boss attacked the monster with the same elemental type, dealing %d damage\n", damage);
        }
    }
    else if (strcmp(monsterType, "Ice") == 0) {
        if (strcmp(bossType, "Fire") == 0) {
            damage = boss_sup_elem_atk(*x, *y);
            printf("\nThe boss attacked the monster with a critical hit, dealing %d damage\n", damage);
        } else if (strcmp(bossType, "Grass") == 0) {
            damage = boss_inf_elem_atk(*y);
            printf("\nThe boss attacked the monster with a weak hit, dealing %d damage\n", damage);
        } else if (strcmp(bossType, "Water") == 0 || strcmp(bossType, "Electric") == 0 || strcmp(bossType, "Ground") == 0) {
            damage = boss_default_attack(*y);
            printf("\nThe boss attacked the monster, dealing %d damage\n", damage);
        } else if (strcmp(bossType, "Ice") == 0) {
            damage = boss_default_attack(*y) - SAME_ELEMENT_DAMAGE;
            if (damage < 0) damage = 0;
            printf("\nThe boss attacked the monster with the same elemental type, dealing %d damage\n", damage);
        }
    }
    else if (strcmp(monsterType, "Ground") == 0) {
        if (strcmp(bossType, "Water") == 0 || strcmp(bossType, "Grass") == 0) {
            damage = boss_sup_elem_atk(*x, *y);
            printf("\nThe boss attacked the monster with a critical hit, dealing %d damage\n", damage);
        } else if (strcmp(bossType, "Fire") == 0 || strcmp(bossType, "Electric") == 0) {
            damage = boss_inf_elem_atk(*y);
            printf("\nThe boss attacked the monster with a weak hit, dealing %d damage\n", damage);
        } else if (strcmp(bossType, "Ice") == 0) {
            damage = boss_default_attack(*y);
            printf("\nThe boss attacked the monster, dealing %d damage\n", damage);
        } else if (strcmp(bossType, "Ground") == 0) {
            damage = boss_default_attack(*y) - SAME_ELEMENT_DAMAGE;
            if (damage < 0) damage = 0;
            printf("\nThe boss attacked the monster with the same elemental type, dealing %d damage\n", damage);
        }
    }
    x->hp -= damage;
    printf("\033[1m%s's HP: %d\033[0m\n", x->name, x->hp);
    if (x->hp < 0) {
        x->hp = 0;
    }
}

void elementTable () {
    char eleMenuInteract[3];
    printf ("\n\033[1m=== Elemental Reaction Table ===\033[0m\n\n");
    printf ("\033[1m%-10s | %-25s | %-25s | %-25s\033[0m\n", 
        "Elements", "Superior to", "Inferior to", "Neutral to");
    printf ("----------------------------------------------------------------------------------");
    printf ("------------\n");
    printf ("%-10s | %-25s | %-25s | %-25s\n", "Fire", "Grass, Ice", "Water, Ground", "Electric");
    printf ("%-10s | %-25s | %-25s | %-25s\n", "Water", "Fire, Ground", "Grass, Electric", "Ice");
    printf ("%-10s | %-25s | %-25s | %-25s\n", "Grass", "Water, Ground", "Fire, Ice", "Electric");
    printf ("%-10s | %-25s | %-25s | %-25s\n", "Electric", "Water", "Ground", "Fire, Grass, Ice");
    printf ("%-10s | %-25s | %-25s | %-25s\n", "Ice", "Grass", "Fire", "Water, Electric, Ground");
    printf ("%-10s | %-25s | %-25s | %-25s\n", "Ground", "Fire, Electric", "Water, Grass", "Ice");
    printf ("\n\nPress 'ET' to exit the Elemental Reaction Table\n > ");
    scanf (" %2s", eleMenuInteract);
    for (int i = 0; i < strlen(eleMenuInteract); i++) {
        eleMenuInteract[i] = toupper(eleMenuInteract[i]);
    }
    if (strcmp (eleMenuInteract, "ET") == 0) {
        return;
    }
}

void Fight(Monster m[], Boss b[], int *levelPtr) {
    printf ("\n\n\033[1mBattle TIPS :\033[0m\n");
    elementTable();
    int optionChoose;
    Boss *boss = &b[*levelPtr - 1];

    printf("\n\n\033[1m** Battle Start **\033[0m\n");

    for (int turn = 1; turn <= 20; turn++) {
        printf("\n--- Round %d ---\n\n", turn);
        if (turn != 1) {
            bossEleSwitch(boss);
        }
        printf ("\033[1m%-3s | %-10s | %-8s | %-6s | %-11s\033[0m\n", 
            "No.", "Monster", "Type", "Level", "Current HP", "Status");
        printf ("----------------------------------------------------\n");
        for (int i = 0; i < MONSTER_COUNT; i++) {
                printf ("%-3d | %-10s | %-8s | %-6d | %-11d\n",
                i + 1,
                m[i].name,
                m[i].type,
                m[i].level,
                m[i].hp);
        }
        printf("\nSelect your monster (1-%d)\n > ", MONSTER_COUNT);

        if (scanf("%d", &optionChoose) != 1) {
            printf("\n\033[1mInvalid input. Please enter a number.\033[0m\n");
            while (getchar() != '\n');
            turn--;
            continue;
        }

        if (optionChoose < 1 || optionChoose > MONSTER_COUNT || m[optionChoose - 1].hp <= 0) {
            printf("\n\033[1mInvalid Selection. You can't select a defeated Monster. Choose again!!\033[0m\n");
            turn--;
            continue;
        }

        Monster *selectedMonster = &m[optionChoose - 1];

        elementalReaction(selectedMonster, boss);
        if (boss->hp <= 0) {
            printf("\n\033[1mThe boss has been defeated! Victory!!\033[0m\n\n");
            *levelPtr += 1;
            return;
        }
        printf("\033[1mBoss HP: %d\033[0m\n", boss->hp);
        bossElementalReact(selectedMonster, boss);


        bool allDefeated = true;
        for (int i = 0; i < MONSTER_COUNT; i++) {
            if (m[i].hp > 0) {
                allDefeated = false;
                break;
            }
        }
        if (allDefeated) {
            printf("\n\033[1mAll your monsters have been defeated. You lose!!\033[0m\n\n");
            return;
        }
    }

    printf("\n\033[1mYou weren't able to defeat the boss within 20 rounds. The boss survives. You lose!!\033[0m\n\n");
}

int main() {

    srand(time(NULL));

    Monster m[MONSTER_COUNT] = {
        {"Flareon", "Fire", 1, 4, 6, 20, 20},
        {"Vaoreon", "Water", 1, 4, 6, 20, 20},
        {"Leafeon", "Grass", 1, 4, 6, 20, 20},
        {"Jolteon", "Electric", 1, 4, 6, 20, 20},
        {"Glaceon", "Ice", 1, 4, 6, 20, 20},
        {"Geopeon", "Ground", 1, 4, 6, 20, 20},
    };

    Boss b[BOSS_COUNT] = {
        {"Water", 1, 7, 9, 40},
        {"Grass", 2, 9, 11, 60},
        {"Electric", 3, 11, 13, 80},
        {"Ground", 4, 13, 15, 100},
    };

    welcomeMenu();
    while (currentLevel <= BOSS_COUNT) {
        if (!displayMenu()) {
            break;
        }
        if (displaySubMenu(m, b)) {
            Fight(m, b, &currentLevel);
        } else {
            break;
        }
    }

    if (currentLevel > BOSS_COUNT) {
        printf("\n\033[1mCongratulations! You have defeated all the bosses and completed the game!!\033[0m\n");
    }

    return 0;
}