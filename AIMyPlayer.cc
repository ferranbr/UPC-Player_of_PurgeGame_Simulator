#include "Player.hh"


/**
 * Write the name of your player and save this file
 * with the same name and .cc extension.
 */
#define PLAYER_NAME VodkaJuniors


struct PLAYER_NAME : public Player {

  /**
   * Factory: returns a new instance of this class.
   * Do not modify this function.
   */
  static Player* factory () {
    return new PLAYER_NAME;
  }

  /**
   * Types and attributes for your player can be defined here.
   */
  const vector<Dir> dirs = {Up,Down,Left,Right};
//accions dels builders durant el dia
void builders_day(int idb) {
    Pos pb_act = citizen(idb).pos;
    queue<pair<Pos,Dir>> q;
    vector<vector<bool>> visitats(board_rows(),vector<bool>(board_cols(),false));
    visitats[pb_act.i][pb_act.j] = true;

    for(Dir  d: dirs) {
        Pos new_pos = pb_act + d;
        if(pos_ok(new_pos) && cell(new_pos).id == -1 && cell(new_pos).type == Street && (cell(new_pos).b_owner == -1 || cell(new_pos).b_owner == me()) && (!visitats[new_pos.i][new_pos.j])) {
            q.push(make_pair(new_pos,d));
            visitats[new_pos.i][new_pos.j] = true;
            if(round()%25 >= 22) {
                build(idb,d);
                return;
            }
            else if(citizen(idb).life < 41) {
                if(cell(new_pos).bonus == Food || cell(new_pos).bonus == Money || cell(new_pos).weapon != NoWeapon) {
                    move(idb,d);
                    return;
                }
            }
            else {
                if(cell(new_pos).bonus == Money || (citizen(idb).life < builder_ini_life() && cell(new_pos).bonus == Food) || cell(new_pos).weapon != NoWeapon) {
                    move(idb,d);
                    return;
                }
            }
        }
    }
    while(!q.empty()) {
        Pos actp = q.front().first;
        Dir actd = q.front().second;
        q.pop();

        for(Dir d2 : dirs) {
            Pos new_pos2 = actp + d2;
            if(pos_ok(new_pos2) && cell(new_pos2).id == -1 && cell(new_pos2).type == Street && cell(new_pos2).b_owner == -1 && (!visitats[new_pos2.i][new_pos2.j])) {
                q.push(make_pair(new_pos2,actd));
                visitats[new_pos2.i][new_pos2.j] = true;
                if(citizen(idb).life < 41) {
                    if(cell(new_pos2).bonus == Food || cell(new_pos2).bonus == Money || cell(new_pos2).weapon != NoWeapon) {
                        move(idb,actd);
                        return;
                    }
                }                
                else {
                    if(cell(new_pos2).bonus == Money || (citizen(idb).life < builder_ini_life() && cell(new_pos2).bonus == Food) || cell(new_pos2).weapon != NoWeapon) {
                        move(idb,actd);
                        return;
                    }
                }
            }
        }
    }
}

//accions dels warriors durant el dia
void warriors_day(int idw) {
    Pos pw_act = citizen(idw).pos;
    queue<pair<Pos,Dir>> q;
    vector<vector<bool>> visitats(board_rows(),vector<bool>(board_cols(),false));
    visitats[pw_act.i][pw_act.j] = true;

    for(Dir d : dirs) {
        Pos new_pos = pw_act + d;
        if(pos_ok(new_pos) && cell(new_pos).id == -1 && cell(new_pos).type == Street && (cell(new_pos).b_owner == -1 || cell(new_pos).b_owner == me()) && (!visitats[new_pos.i][new_pos.j])) {
            q.push(make_pair(new_pos,d));
            visitats[new_pos.i][new_pos.j] = true;
            if(citizen(idw).life < 81) {
                if(cell(new_pos).bonus == Food || cell(new_pos).weapon == Bazooka || cell(new_pos).weapon == Gun || cell(new_pos).bonus == Money) {
                    move(idw,d);
                    return;
                }
            }
            else {
                if(cell(new_pos).weapon == Bazooka || cell(new_pos).weapon == Gun || (citizen(idw).life < warrior_ini_life() && cell(new_pos).bonus == Food) || cell(new_pos).bonus == Money) {
                    move(idw,d);
                    return;
                }
            }
        }
    }
    while(!q.empty()) {
        Pos actp = q.front().first;
        Dir actd = q.front().second;
        q.pop();
        for(Dir d2 : dirs) {
            Pos new_pos2 = actp + d2;
            if(pos_ok(new_pos2) && cell(new_pos2).id == -1 && cell(new_pos2).type == Street && (cell(new_pos2).b_owner == -1 || cell(new_pos2).b_owner == me()) && (!visitats[new_pos2.i][new_pos2.j])) {
                q.push(make_pair(new_pos2,actd));
                visitats[new_pos2.i][new_pos2.j] = true;
                if(citizen(idw).life < 81) {
                    if(cell(new_pos2).bonus == Food || cell(new_pos2).weapon == Bazooka || cell(new_pos2).weapon == Gun || cell(new_pos2).bonus == Money) {
                        move(idw,actd);
                        return;
                    }
                }
                else {
                    if(cell(new_pos2).weapon == Bazooka || cell(new_pos2).weapon == Gun || (citizen(idw).life < builder_ini_life() && cell(new_pos2).bonus == Food) || cell(new_pos2).bonus == Money) {
                        move(idw,actd);
                        return;
                    }
                }
            }
        }
    }
}

//accions dels builders durant la nit
void builders_night(int idb) {
    Pos pb_act = citizen(idb).pos;
    queue<pair<Pos,Dir>> q;
    vector<vector<bool>> visitats(board_rows(),vector<bool>(board_cols(),false));
    visitats[pb_act.i][pb_act.j] = true;

    for(Dir d : dirs) {
        Pos new_pos = pb_act + d;
        if((citizen(idb).life < 21 || round()%25 >= 15) && cell(pb_act).b_owner == me()) return;
        else if(citizen(idb).life < 21 || round()%25 >= 15) {
            if(pos_ok(new_pos) && cell(new_pos).type == Street && cell(new_pos).id == -1 && cell(new_pos).b_owner == me() && (!visitats[new_pos.i][new_pos.j])) {
                move(idb,d);
                return;
            }
            else if(pos_ok(new_pos) && cell(new_pos).type == Street && cell(new_pos).id == -1  && (cell(new_pos).b_owner == -1 || cell(new_pos).b_owner == me()) && (!visitats[new_pos.i][new_pos.j])) {
                q.push(make_pair(new_pos,d));
                visitats[new_pos.i][new_pos.j] = true;
                if ((citizen(idb).life < builder_ini_life() && cell(new_pos).bonus == Food) || cell(new_pos).bonus == Money || cell(new_pos).weapon != NoWeapon) {
                    move(idb,d);
                    return;
                }
            }
            else if(pos_ok(new_pos) && cell(new_pos).type == Street && cell(new_pos).id != -1 && cell(new_pos).b_owner == -1 && (!visitats[new_pos.i][new_pos.j]) && (citizen(cell(new_pos).id).player != me() && citizen(cell(new_pos).id).type == Builder)) {
                move(idb,d);
                return;
            } 
        }
        else {
            if(pos_ok(new_pos) && cell(new_pos).type == Street && cell(new_pos).id == -1  && (cell(new_pos).b_owner == -1 || cell(new_pos).b_owner == me()) && (!visitats[new_pos.i][new_pos.j])) {
                q.push(make_pair(new_pos,d));
                visitats[new_pos.i][new_pos.j] = true;
                if ((citizen(idb).life < builder_ini_life() && cell(new_pos).bonus == Food) || cell(new_pos).bonus == Money || cell(new_pos).weapon != NoWeapon) {
                    move(idb,d);
                    return;
                }
            }
            
            else if(pos_ok(new_pos) && cell(new_pos).type == Street && cell(new_pos).id != -1 && cell(new_pos).b_owner == -1 && (!visitats[new_pos.i][new_pos.j]) && (citizen(cell(new_pos).id).player != me() && citizen(cell(new_pos).id).type == Builder)) {
                move(idb,d);
                return;
            }
            else if(pos_ok(new_pos) && cell(new_pos).type == Street && cell(new_pos).id == -1 && cell(new_pos).b_owner == me() && (!visitats[new_pos.i][new_pos.j])) {
                move(idb,d);
                return;
            }
        }     
    }
    while(!q.empty()) {
        Pos actp = q.front().first;
        Dir actd = q.front().second;
        q.pop();
        for(Dir d2 : dirs) {
            Pos new_pos2 = actp + d2;
            if(citizen(idb).life < 21 || round()%25 >= 15) {
                if(pos_ok(new_pos2) && cell(new_pos2).type == Street && cell(new_pos2).id == -1 && cell(new_pos2).b_owner == me() && (!visitats[new_pos2.i][new_pos2.j])) {
                    move(idb,actd);
                    return;
                }
                else if(pos_ok(new_pos2) && cell(new_pos2).type == Street && cell(new_pos2).id == -1  && (cell(new_pos2).b_owner == -1 || cell(new_pos2).b_owner == me()) && (!visitats[new_pos2.i][new_pos2.j])) {
                    q.push(make_pair(new_pos2,actd));
                    visitats[new_pos2.i][new_pos2.j] = true;
                    if ((citizen(idb).life < builder_ini_life() && cell(new_pos2).bonus == Food) || cell(new_pos2).bonus == Money || cell(new_pos2).weapon != NoWeapon) {
                        move(idb,actd);
                        return;
                    }
                }
                else if(pos_ok(new_pos2) && cell(new_pos2).type == Street && cell(new_pos2).id != -1 && cell(new_pos2).b_owner == -1 && (!visitats[new_pos2.i][new_pos2.j]) && (citizen(cell(new_pos2).id).player != me() && citizen(cell(new_pos2).id).type == Builder)) {
                    move(idb,actd);
                    return;
                } 
            }
            else {
                if(pos_ok(new_pos2) && cell(new_pos2).type == Street && cell(new_pos2).id == -1  && (cell(new_pos2).b_owner == -1 || cell(new_pos2).b_owner == me()) && (!visitats[new_pos2.i][new_pos2.j])) {
                    q.push(make_pair(new_pos2,actd));
                    visitats[new_pos2.i][new_pos2.j] = true;
                    if ((citizen(idb).life < builder_ini_life() && cell(new_pos2).bonus == Food) || cell(new_pos2).bonus == Money || cell(new_pos2).weapon != NoWeapon) {
                        move(idb,actd);
                        return;
                    }
                }
                else if(pos_ok(new_pos2) && cell(new_pos2).type == Street && cell(new_pos2).id != -1 && cell(new_pos2).b_owner == -1 && (!visitats[new_pos2.i][new_pos2.j]) && (citizen(cell(new_pos2).id).player != me() && citizen(cell(new_pos2).id).type == Builder)) {
                    move(idb,actd);
                    return;
                } 
                else if(pos_ok(new_pos2) && cell(new_pos2).type == Street && cell(new_pos2).id == -1 && cell(new_pos2).b_owner == me() && (!visitats[new_pos2.i][new_pos2.j])) {
                    move(idb,actd);
                    return;
                }
            }
        }
    }
}

//accions dels warriors durant la nit
void warriors_night(int idw) {
    Pos pw_act = citizen(idw).pos;
    queue<pair<Pos,Dir>> q;
    vector<vector<bool>> visitats(board_rows(),vector<bool>(board_cols(),false));
    visitats[pw_act.i][pw_act.j] = true;
    for(Dir d : dirs) {
        Pos new_pos = pw_act + d;
        if(citizen(idw).life < 41 && citizen(idw).weapon != Bazooka && cell(pw_act).b_owner == me()) return;
        else if(citizen(idw).life < 41 && citizen(idw).weapon != Bazooka) {
            if(pos_ok(new_pos) && cell(new_pos).type == Street && cell(new_pos).id == -1 && cell(new_pos).b_owner == me() && (!visitats[new_pos.i][new_pos.j])) {
                move(idw,d);
                return;
            }
            else if(pos_ok(new_pos) && cell(new_pos).type == Street && cell(new_pos).id == -1 && cell(new_pos).b_owner == -1 && (!visitats[new_pos.i][new_pos.j])) {
                q.push(make_pair(new_pos,d));
                visitats[new_pos.i][new_pos.j] = true;
                if(cell(new_pos).bonus == Food || cell(new_pos).bonus == Money || cell(new_pos).weapon != NoWeapon) {
                    move(idw,d);
                    return;
                }
            }
            else if(pos_ok(new_pos) && cell(new_pos).type == Street && cell(new_pos).id != -1 && cell(new_pos).b_owner == -1 && citizen(cell(new_pos).id).player != me() && (!visitats[new_pos.i][new_pos.j])) {

                if((citizen(cell(new_pos).id).type == Warrior && citizen(cell(new_pos).id).weapon < citizen(cell(pw_act).id).weapon) || citizen(cell(new_pos).id).type == Builder) {
                    move(idw,d);
                    return;
                }
            } 
        }
        else {
            if(pos_ok(new_pos) && cell(new_pos).type == Street && cell(new_pos).id != -1 && cell(new_pos).b_owner == -1 && citizen(cell(new_pos).id).player != me() && (!visitats[new_pos.i][new_pos.j])) {

                if((citizen(cell(new_pos).id).type == Warrior && citizen(cell(new_pos).id).weapon < citizen(cell(pw_act).id).weapon) || citizen(cell(new_pos).id).type == Builder) {
                    move(idw,d);
                    return;
                }
            }
            else if(pos_ok(new_pos) && cell(new_pos).type == Street && cell(new_pos).id == -1 && cell(new_pos).b_owner == -1 && (!visitats[new_pos.i][new_pos.j])) {
                q.push(make_pair(new_pos,d));
                visitats[new_pos.i][new_pos.j] = true;
                if((citizen(idw).life < warrior_ini_life() && cell(new_pos).bonus == Food) || cell(new_pos).weapon != NoWeapon || cell(new_pos).bonus == Money) {
                    move(idw,d);
                    return;
                }
            }
        }
    }
    while(!q.empty()) {
        Pos actp = q.front().first;
        Dir actd = q.front().second;
        q.pop();
        for(Dir d2 : dirs) {
            Pos new_pos2 = actp + d2;
            if(citizen(idw).life < 41 && citizen(idw).weapon != Bazooka) {
                if(pos_ok(new_pos2) && cell(new_pos2).type == Street && cell(new_pos2).id == -1 && cell(new_pos2).b_owner == me() && (!visitats[new_pos2.i][new_pos2.j])) {
                    move(idw,actd);
                    return;
                }
                else if(pos_ok(new_pos2) && cell(new_pos2).type == Street && cell(new_pos2).id == -1 && cell(new_pos2).b_owner == -1 && (!visitats[new_pos2.i][new_pos2.j])) {
                    q.push(make_pair(new_pos2,actd));
                    visitats[new_pos2.i][new_pos2.j] = true;
                    if(cell(new_pos2).bonus == Food || cell(new_pos2).bonus == Money || cell(new_pos2).weapon != NoWeapon) {
                        move(idw,actd);
                        return;
                    }   
                }
                else if(pos_ok(new_pos2) && cell(new_pos2).type == Street && cell(new_pos2).id != -1 && cell(new_pos2).b_owner == -1 && citizen(cell(new_pos2).id).player != me() && (!visitats[new_pos2.i][new_pos2.j])) {

                    if((citizen(cell(new_pos2).id).type == Warrior && citizen(cell(new_pos2).id).weapon < citizen(cell(pw_act).id).weapon) || citizen(cell(new_pos2).id).type == Builder) {
                        move(idw,actd);
                        return;
                    }
                } 
            }
            else {
                if(pos_ok(new_pos2) && cell(new_pos2).type == Street && cell(new_pos2).id != -1 && cell(new_pos2).b_owner == -1 && citizen(cell(new_pos2).id).player != me() && (!visitats[new_pos2.i][new_pos2.j])) {

                    if((citizen(cell(new_pos2).id).type == Warrior && citizen(cell(new_pos2).id).weapon < citizen(cell(pw_act).id).weapon) || citizen(cell(new_pos2).id).type == Builder) {
                        move(idw,actd);
                        return;
                    }
                }
                else if(pos_ok(new_pos2) && cell(new_pos2).type == Street && cell(new_pos2).id == -1 && cell(new_pos2).b_owner == -1 && (!visitats[new_pos2.i][new_pos2.j])) {
                    q.push(make_pair(new_pos2,actd));
                    visitats[new_pos2.i][new_pos2.j] = true;
                    if((citizen(idw).life < warrior_ini_life() && cell(new_pos2).bonus == Food) || cell(new_pos2).weapon != NoWeapon || cell(new_pos2).bonus == Money) {
                        move(idw,actd);
                        return;
                    }
                } 
            }
        }
    }
}

  /**
   * Play method, invoked once per each round.
   */

  virtual void play () {

    vector<int> b = builders(me());
    vector<int> w = warriors(me());

    if(is_day()) {
        for(int idb : b) builders_day(idb);

        for(int idw : w) warriors_day(idw);              
    }

    else {
        for(int idb : b) builders_night(idb);
        
        for(int idw : w) warriors_night(idw);
    }
  }

};


/**
 * Do not modify the following line.
 */
RegisterPlayer(PLAYER_NAME);