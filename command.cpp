#include <algorithm>
#include <cmath>
#include <ios>
#include <iostream>
#include <memory>
#include <ostream>
#include <stack>
#include <set>
#include <stdexcept>
#include <unordered_map>

using namespace std;

enum class CommandType
{
    TRANSFORM,
    UNDO,
    REDO
};

using uuid = int;

class Command
{
protected:
    CommandType type;
    uuid obj_id;
public:
    virtual ~Command() = default;
    Command(CommandType t) : type {t} {}
    Command(CommandType t, uuid obj_id) : type{t}, obj_id{obj_id} {}
    virtual void execute() = 0;
    CommandType Type() { return type; }
    uuid Obj() { return obj_id; }
};

struct Transform
{
    float d_x;
    float d_y;
};

class ArtObject
{
protected:
    uuid obj_id;
public:
    virtual ~ArtObject() = default;
    ArtObject(uuid obj_id) : obj_id{obj_id} {}
    uuid get_id() const { return obj_id; }
};

class Rectangle : public ArtObject
{
    float top, left, right, bottom;
public:
    Rectangle(uuid obj_id) : ArtObject(obj_id), top{0.f}, left{0.f}, right{1.f}, bottom{1.f} {}

    void TransformRect(float dx, float dy)
    {
        left += dx;
        right += dx;
        top += dy;
        bottom += dy;
    }

    friend ostream& operator<<(ostream& oss, const Rectangle& rect)
    {
        oss << "[L, T, R, B] : ["<<rect.left << ", " << rect.top << ", " << rect.right << ", " << rect.bottom << "]";
        return oss;
    }
};

set<uuid> artwork;
unordered_map<uuid, shared_ptr<ArtObject>> artwork_map;

stack<unique_ptr<Command>> undoStack;
stack<unique_ptr<Command>> redoStack;

static uuid rect_id = 100;

class TransformCommand : public Command
{
public:
    Transform tx;
    TransformCommand(uuid obj_id, const Transform& tx) : Command(CommandType::TRANSFORM, obj_id), tx{tx} {};
    void execute() override
    {
        auto ptr = artwork_map[obj_id];
        auto rectPtr = static_pointer_cast<Rectangle>(ptr);
        rectPtr->TransformRect(tx.d_x, tx.d_y);
        cout << "Executing Transform" << endl;
    }
};

class UndoCommand : public Command
{
public:
    UndoCommand() : Command(CommandType::UNDO) {};
    void execute() override
    {
        if (undoStack.size() == 0) return;

        auto command = std::move(undoStack.top());
        undoStack.pop();
    
        switch (command->Type()) {
            case CommandType::TRANSFORM:
            {
                TransformCommand* txPtr = dynamic_cast<TransformCommand*>(command.get());
                TransformCommand undoTx {txPtr->Obj(), {-(txPtr->tx.d_x), -(txPtr->tx.d_y)}};
                undoTx.execute();

                redoStack.push(std::move(command));
                break;
            }
            case CommandType::REDO:
            case CommandType::UNDO:
            {

            }
        }
    
        cout << "Executing Undo" << endl;
    }
};

class RedoCommand : public Command
{
public:
    RedoCommand() : Command(CommandType::REDO){};
    void execute() override
    {
        if (redoStack.size() == 0) return;

        auto command = std::move(redoStack.top());
        redoStack.pop();
    
        switch (command->Type()) {
            case CommandType::TRANSFORM:
            {
                TransformCommand* txPtr = dynamic_cast<TransformCommand*>(command.get());
                TransformCommand redoTx {txPtr->Obj(), {(txPtr->tx.d_x), (txPtr->tx.d_y)}};
                redoTx.execute();

                undoStack.push(std::move(command));
                break;
            }
            case CommandType::REDO:
            case CommandType::UNDO:
            {

            }
        }

        cout << "Executing Redo" << endl;
    }
};

void TransformRect(Rectangle& rect, float dx, float dy)
{
    TransformCommand t(rect.get_id(), {dx, dy});
    t.execute();
    undoStack.push(make_unique<TransformCommand>(t));
}

int main()
{

    {
        auto rect = make_shared<Rectangle>(rect_id);
        artwork.insert(rect_id);
        artwork_map[rect_id] = rect;
        rect_id += 1;

        cout << "Fresh Rect : " << *rect << endl;
        TransformRect(*rect, 10, 10);
        cout << "After Tx : " << *rect << endl;

        UndoCommand undo;
        undo.execute();
        cout << "After Undo : " << *rect << endl;

        RedoCommand redo;
        redo.execute();
        cout << "After Redo : " << *rect << endl;

        undo.execute();
        cout << "After Undo : " << *rect << endl;

    }

    return 0;
}