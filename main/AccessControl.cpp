#include "AccessControl.h"

AccessControl::AccessControl(UserManager &m, int maxPeople)
: manager(m), maxPeople(maxPeople) {}

Event AccessControl::handleAccess(byte *uid) {
  Event e;
  e.type = EVENT_WRONG;
  e.userID = -1;

  int id = manager.findUser(uid);
  if(id == -1) return e;

  if(!manager.isUserInRoom(id)) {
    if(manager.getPeopleCount() >= maxPeople){
      e.type = EVENT_ROOM_FULL;
      e.userID = id;
      return e;
    }

    manager.setUserInRoom(id, true);
    e.type = EVENT_USER_IN;
    e.userID = id;
    return e;
  }

  manager.setUserInRoom(id, false);
  e.type = EVENT_USER_OUT;
  e.userID = id;
  return e;
}
