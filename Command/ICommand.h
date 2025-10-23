#ifndef ICOMMAND_H
#define ICOMMAND_H

struct ICommand {
    virtual void Execute() = 0;
    virtual void Undo() = 0;
    virtual ~ICommand() = default;
};

#endif