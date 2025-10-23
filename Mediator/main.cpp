#include <iostream>
#include "ChatMediator.h"
#include "User.h"

int main() {
    ChatMediator mediator;

    User alice("Алиса");
    User bob("Боб");
    User charlie("Чарли");


    alice.JoinChannel(&mediator, "general");
    bob.JoinChannel(&mediator, "general");


    charlie.JoinChannel(&mediator, "random");


    alice.Send("general", "Привет всем!");
    bob.Send("general", "Привет, Алиса!");

    alice.SendPrivate("general", "Приватное сообщение Бобу", &charlie);


    charlie.JoinChannel(&mediator, "general");
    charlie.Send("general", "Теперь я в general!");

    bob.SendPrivate("general", "Приватно: как дела?", &charlie);

    bob.LeaveChannel("general");
    return 0;
}