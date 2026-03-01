#ifndef EVENT_SYSTEM_H
#define EVENT_SYSTEM_H

enum EventType {
  EVENT_NONE,
  EVENT_USER_IN,
  EVENT_USER_OUT,
  EVENT_ROOM_FULL,
  EVENT_WRONG,
  EVENT_USER_ADDED,
  EVENT_USER_REMOVED
};

struct Event {
  EventType type;
  int userID;
};

#endif
