/* Ticket Counter - Answer to Sell
   DSA mini project: circular Queue (FIFO) + Array question bank + CRUD
   Build: gcc ticket_counter.c -o ticket_counter
   Run:   ./ticket_counter   (Windows: ticket_counter.exe) */
#include <stdio.h>
#include <string.h>

#define MAXQ 20
#define MAXC 10
#define TEXT 100

typedef struct {
    int id;
    char question[TEXT];
    char option[3][TEXT];
    int correct; /* 1, 2 or 3 */
} Question;

typedef struct {
    int id;
    char name[TEXT];
} Customer;

Question bank[MAXQ];
int qCount = 0;

Customer line[MAXC];
int front = -1, rear = -1, count = 0;
int lives = 3, score = 0, sold = 0, asked = 0;

/* read a line of text safely */
static void readLine(char *buf, int size) {
    fgets(buf, size, stdin);
    buf[strcspn(buf, "\n")] = '\0';
}

static void clearInput(void) {
    int ch;
    while ((ch = getchar()) != '\n' && ch != EOF) { }
}

static int readInt(void) {
    int v;
    if (scanf("%d", &v) != 1) { clearInput(); return -1; }
    clearInput();
    return v;
}

int findQuestion(int id) {
    int i;
    for (i = 0; i < qCount; i++)
        if (bank[i].id == id) return i;
    return -1;
}

void loadSamples(void) {
    Question s[] = {
        {1, "Which data structure follows FIFO?", {"Stack", "Queue", "Tree"}, 2},
        {2, "Which operation removes the front item of a queue?", {"Push", "Enqueue", "Dequeue"}, 3},
        {3, "How is the next rear index found in a circular queue?", {"rear + 2", "rear - 1", "(rear + 1) % MAX"}, 3},
        {4, "What is the time complexity of enqueue?", {"O(n)", "O(1)", "O(log n)"}, 2},
        {5, "Which structure follows LIFO?", {"Queue", "Stack", "Array"}, 2}
    };
    int i;
    for (i = 0; i < 5; i++) bank[qCount++] = s[i];
}

void addQuestion(void) {
    Question q;
    int i;
    if (qCount == MAXQ) { printf("Question bank is full.\n"); return; }
    printf("Enter question ID: ");
    q.id = readInt();
    if (findQuestion(q.id) != -1) { printf("ID already exists.\n"); return; }
    printf("Enter question: ");
    readLine(q.question, TEXT);
    for (i = 0; i < 3; i++) {
        printf("Enter option %d: ", i + 1);
        readLine(q.option[i], TEXT);
    }
    printf("Correct option (1-3): ");
    q.correct = readInt();
    if (q.correct < 1 || q.correct > 3) {
        printf("Invalid correct option. Question not added.\n");
        return;
    }
    bank[qCount++] = q;
    printf("Question created successfully.\n");
}

void displayQuestions(void) {
    int i;
    if (qCount == 0) { printf("No questions available.\n"); return; }
    for (i = 0; i < qCount; i++) {
        printf("\nID: %d | %s\n", bank[i].id, bank[i].question);
        printf("1. %s\n2. %s\n3. %s\n", bank[i].option[0], bank[i].option[1], bank[i].option[2]);
        printf("Correct option: %d\n", bank[i].correct);
    }
}

void updateQuestion(void) {
    int id, p, i, c;
    printf("Enter question ID to update: ");
    id = readInt();
    p = findQuestion(id);
    if (p == -1) { printf("Question ID not found.\n"); return; }
    printf("Enter new question: ");
    readLine(bank[p].question, TEXT);
    for (i = 0; i < 3; i++) {
        printf("Enter new option %d: ", i + 1);
        readLine(bank[p].option[i], TEXT);
    }
    printf("Enter new correct option (1-3): ");
    c = readInt();
    if (c < 1 || c > 3) {
        printf("Invalid option. Correct answer kept as %d.\n", bank[p].correct);
        return;
    }
    bank[p].correct = c;
    printf("Question updated.\n");
}

void deleteQuestion(void) {
    int id, p, i;
    printf("Enter question ID to delete: ");
    id = readInt();
    p = findQuestion(id);
    if (p == -1) { printf("Question ID not found.\n"); return; }
    for (i = p; i < qCount - 1; i++) bank[i] = bank[i + 1];
    qCount--;
    printf("Question deleted.\n");
}

void enqueue(void) {
    Customer c;
    if (count == MAXC) { printf("Queue Overflow. Cannot add customer.\n"); return; }
    printf("Enter customer ID: ");
    c.id = readInt();
    printf("Enter customer name: ");
    readLine(c.name, TEXT);
    if (count == 0) front = 0;
    rear = (rear + 1) % MAXC;
    line[rear] = c;
    count++;
    printf("%s added to the rear of the queue.\n", c.name);
}

Customer dequeue(void) {
    Customer c = line[front];
    if (count == 1) front = rear = -1;
    else front = (front + 1) % MAXC;
    count--;
    return c;
}

void displayQueue(void) {
    int i, pos;
    if (count == 0) { printf("Queue is empty.\n"); return; }
    printf("FRONT -> ");
    for (i = 0; i < count; i++) {
        pos = (front + i) % MAXC;
        printf("[%d: %s] ", line[pos].id, line[pos].name);
    }
    printf("<- REAR\n");
}

void serveCustomer(void) {
    int answer, qi;
    Customer c;
    if (lives == 0) { printf("Game over. Restart the program to play again.\n"); return; }
    if (count == 0) { printf("No waiting customers.\n"); return; }
    if (qCount == 0) { printf("Add at least one question first.\n"); return; }

    c = line[front];
    qi = asked % qCount;
    printf("\nCustomer at FRONT: %s (ID %d)\n", c.name, c.id);
    printf("%s\n", bank[qi].question);
    printf("1. %s\n2. %s\n3. %s\n", bank[qi].option[0], bank[qi].option[1], bank[qi].option[2]);
    printf("Your answer: ");
    answer = readInt();

    if (answer == bank[qi].correct) {
        printf("Correct! Ticket sold to %s.\n", c.name);
        score += 10;
        sold++;
        asked++;
        c = dequeue();
        printf("%s removed using DEQUEUE.\n", c.name);
    } else {
        lives--;
        printf("Wrong answer! Lives remaining: %d\n", lives);
    }

    if (lives == 0) printf("GAME OVER: No lives left.\n");
    else if (count == 0) printf("YOU WIN: All waiting customers have been served.\n");
}

void report(void) {
    printf("\n----- GAME REPORT -----\n");
    printf("Tickets sold : %d\n", sold);
    printf("Score        : %d\n", score);
    printf("Lives left   : %d\n", lives);
    printf("Waiting      : %d\n", count);
    printf("-----------------------\n");
}

int main(void) {
    int choice;
    loadSamples();
    do {
        printf("\n===== TICKET COUNTER =====\n");
        printf("1. Add question (Create)\n");
        printf("2. Display questions (Read)\n");
        printf("3. Update question\n");
        printf("4. Delete question\n");
        printf("5. Add customer (Enqueue)\n");
        printf("6. Display customer queue\n");
        printf("7. Serve front customer\n");
        printf("8. Game report\n");
        printf("0. Exit\n");
        printf("Enter choice: ");
        choice = readInt();
        switch (choice) {
            case 1: addQuestion(); break;
            case 2: displayQuestions(); break;
            case 3: updateQuestion(); break;
            case 4: deleteQuestion(); break;
            case 5: enqueue(); break;
            case 6: displayQueue(); break;
            case 7: serveCustomer(); break;
            case 8: report(); break;
            case 0: printf("Thank you.\n"); break;
            default: printf("Invalid menu choice. Try again.\n");
        }
    } while (choice != 0);
    return 0;
}
