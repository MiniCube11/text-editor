export module edit;
import position;

// newline, backspace, insert, delete
export class Edit {
public:
    virtual ~Edit() = default;
    virtual Position undo() = 0;
};
