
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define DECK_SIZE 52

typedef struct {
    int rank;
    int suit;
} Card;

// カードのマーク
const char *suits[] = {
    "スペード", "ハート", "ダイヤ", "クラブ"
};

// カードの数字を表示
void printCard(Card card) {
    if (card.rank == 1) {
        printf("%sのA", suits[card.suit]);
    } else if (card.rank == 11) {
        printf("%sのJ", suits[card.suit]);
    } else if (card.rank == 12) {
        printf("%sのQ", suits[card.suit]);
    } else if (card.rank == 13) {
        printf("%sのK", suits[card.suit]);
    } else {
        printf("%sの%d", suits[card.suit], card.rank);
    }
}

// 山札を作成
void createDeck(Card deck[]) {
    int index = 0;

    for (int suit = 0; suit < 4; suit++) {
        for (int rank = 1; rank <= 13; rank++) {
            deck[index].rank = rank;
            deck[index].suit = suit;
            index++;
        }
    }
}

// 山札をシャッフル
void shuffleDeck(Card deck[]) {
    for (int i = DECK_SIZE - 1; i > 0; i--) {
        int j = rand() % (i + 1);

        Card temp = deck[i];
        deck[i] = deck[j];
        deck[j] = temp;
    }
}

// カードの点数を計算
int calculateScore(Card hand[], int count) {
    int score = 0;
    int aceCount = 0;

    for (int i = 0; i < count; i++) {
        int rank = hand[i].rank;

        if (rank == 1) {
            score += 11;
            aceCount++;
        } else if (rank >= 10) {
            score += 10;
        } else {
            score += rank;
        }
    }

    // 21を超える場合、Aを11から1に変更
    while (score > 21 && aceCount > 0) {
        score -= 10;
        aceCount--;
    }

    return score;
}

// 手札を表示
void printHand(Card hand[], int count) {
    for (int i = 0; i < count; i++) {
        printCard(hand[i]);
        printf("\n");
    }

    printf("合計点数: %d\n",
           calculateScore(hand, count));
}

// 山札からカードを引く
Card drawCard(Card deck[], int *deckIndex) {
    return deck[(*deckIndex)++];
}

// ゲーム本体
void playGame(void) {
    Card deck[DECK_SIZE];
    Card player[DECK_SIZE];
    Card dealer[DECK_SIZE];

    int deckIndex = 0;
    int playerCount = 0;
    int dealerCount = 0;
    int choice;

    createDeck(deck);
    shuffleDeck(deck);

    // 初期カードを配る
    player[playerCount++] = drawCard(deck, &deckIndex);
    dealer[dealerCount++] = drawCard(deck, &deckIndex);
    player[playerCount++] = drawCard(deck, &deckIndex);
    dealer[dealerCount++] = drawCard(deck, &deckIndex);

    printf("\n===== BLACKJACK =====\n");

    printf("\n【あなたの手札】\n");
    printHand(player, playerCount);

    printf("\n【ディーラーの手札】\n");
    printCard(dealer[0]);
    printf("\n伏せカード\n");

    // プレイヤーのターン
    while (calculateScore(player, playerCount) < 21) {
        printf("\n1: Hit（カードを引く）\n");
        printf("2: Stand（勝負する）\n");
        printf("選択してください: ");

        if (scanf("%d", &choice) != 1) {
            int ch;
            while ((ch = getchar()) != '\n' && ch != EOF);
            printf("数字を入力してください。\n");
            continue;
        }

        if (choice == 1) {
            player[playerCount++] = drawCard(deck, &deckIndex);

            printf("\n【あなたの手札】\n");
            printHand(player, playerCount);

            if (calculateScore(player, playerCount) > 21) {
                printf("\nバースト！あなたの負けです。\n");
                return;
            }
        } else if (choice == 2) {
            break;
        } else {
            printf("1か2を入力してください。\n");
        }
    }

    // ディーラーのターン
    printf("\n【ディーラーの手札】\n");
    printHand(dealer, dealerCount);

    while (calculateScore(dealer, dealerCount) < 17) {
        printf("\nディーラーがカードを引きます。\n");

        dealer[dealerCount++] = drawCard(deck, &deckIndex);
        printHand(dealer, dealerCount);
    }

    int playerScore = calculateScore(player, playerCount);
    int dealerScore = calculateScore(dealer, dealerCount);

    printf("\n===== 結果 =====\n");
    printf("あなた: %d点\n", playerScore);
    printf("ディーラー: %d点\n", dealerScore);

    if (dealerScore > 21) {
        printf("ディーラーがバースト！あなたの勝ちです！\n");
    } else if (playerScore > dealerScore) {
        printf("あなたの勝ちです！\n");
    } else if (playerScore < dealerScore) {
        printf("あなたの負けです。\n");
    } else {
        printf("引き分けです。\n");
    }
}

int main(void) {
    srand((unsigned int)time(NULL));

    int replay;

    do {
        playGame();

        printf("\nもう一度プレイしますか？\n");
        printf("1: はい / 2: いいえ\n");
        printf("選択してください: ");

        if (scanf("%d", &replay) != 1) {
            replay = 2;
        }

    } while (replay == 1);

    printf("\nゲームを終了します。\n");

    return 0;
}
