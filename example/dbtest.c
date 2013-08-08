#include <lwqq/lwqq.h>
#include <lwqq/lwdb.h>
#define LOOP_EMBED
#include "eventloop.c"

void write_back_database(LwqqClient* lc)
{
    LwdbUserDB* db = lwdb_userdb_new("2501542492", NULL, 0);
    LwqqBuddy* b;
    lwdb_userdb_begin(db);
    LIST_FOREACH(b,&lc->friends,entries){
        printf("[qq: %s]\n",b->qqnumber);
        if(b->last_modify == LWQQ_LAST_MODIFY_UNKNOW || b->last_modify == LWQQ_LAST_MODIFY_RESET){
            lwdb_userdb_insert_buddy_info(db, b);
        }
    }
    lwdb_userdb_commit(db);
    lwdb_userdb_close(db);
}
void startup(LwqqClient* lc)
{
    LwdbUserDB* db = lwdb_userdb_new("2501542492", NULL, 0);
    lwdb_userdb_flush_buddies(db, 5, 0);
    lwdb_userdb_query_qqnumbers(db, lc);
    LwqqBuddy* b;
    LwqqAsyncEvset* set = lwqq_async_evset_new();
    LwqqAsyncEvent* ev;
    LIST_FOREACH(b,&lc->friends,entries){
        if(b->last_modify == LWQQ_LAST_MODIFY_UNKNOW){
            ev = lwqq_info_get_friend_qqnumber(lc, b);
            lwqq_async_evset_add_event(set, ev);
        }
        if(b->last_modify == LWQQ_LAST_MODIFY_UNKNOW || b->last_modify == LWQQ_LAST_MODIFY_RESET){
            ev = lwqq_info_get_single_long_nick(lc, b);
            lwqq_async_evset_add_event(set, ev);
            ev = lwqq_info_get_level(lc, b);
            lwqq_async_evset_add_event(set, ev);
        }else{
            lwdb_userdb_query_buddy(db, b);
        }
    }
    lwdb_userdb_close(db);
    lwqq_async_add_evset_listener(set, _C_(p,write_back_database,lc));
}
int main(){
    LwqqClient* lc = lwqq_client_new("2501542492", "1234567890");
    login_process(lc);
    info_process(lc);
    loop_process(lc,startup);

    logout_process(lc);
}
