#include "UserManager.h"

UserManager::UserManager() {
  resetAll();
}

void UserManager::resetAll() {
  for(int i = 0; i < MAX_USERS; i++){
    users[i].active = false;
    users[i].inRoom = false;
  }
}

bool UserManager::addUser(byte *uid) {
  if(isUserExist(uid)) return false;

  for(int i = 0; i < MAX_USERS; i++){
    if(!users[i].active){
      memcpy(users[i].uid, uid, UID_SIZE);
      users[i].active = true;
      users[i].inRoom = false;
      return true;
    }
  }
  return false;
}

bool UserManager::removeUser(byte *uid) {
  int id = findUser(uid);
  if(id == -1) return false;

  users[id].active = false;
  users[id].inRoom = false;
  return true;
}

int UserManager::findUser(byte *uid) {
  for(int i = 0; i < MAX_USERS; i++){
    if(users[i].active){
      if(memcmp(users[i].uid, uid, UID_SIZE) == 0)
        return i;
    }
  }
  return -1;
}

bool UserManager::isUserExist(byte *uid) {
  return findUser(uid) != -1;
}

bool UserManager::isUserInRoom(int id) {
  return users[id].inRoom;
}

void UserManager::setUserInRoom(int id, bool state) {
  users[id].inRoom = state;
}

int UserManager::getPeopleCount() {
  int c = 0;
  for(int i = 0; i < MAX_USERS; i++)
    if(users[i].active && users[i].inRoom) c++;
  return c;
}
