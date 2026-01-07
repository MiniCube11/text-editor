export module controller;
import key;

export class Controller {
public:
    virtual Key getKey() = 0;
    virtual ~Controller() = default;
};
