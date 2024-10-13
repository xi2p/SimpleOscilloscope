#ifndef __UI_H_
#define __UI_H_
#define EVENT_ROLL_Right 0x00
#define EVENT_ROLL_LEFT 0x01
#define EVENT_PRESS_KEY 0x02
#define EVENT_ENTER 0x03
enum Event{RollLeft=EVENT_ROLL_LEFT, RollRight=EVENT_ROLL_Right, PressKey=EVENT_PRESS_KEY, Enter=EVENT_ENTER};

void UI_init(void);
void AppendEvent(enum Event event);
void ExecuteUIEvents(void);
void RefreshUI(void);

#endif
