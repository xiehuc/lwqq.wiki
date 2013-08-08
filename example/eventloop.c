#include <lwqq/lwqq.h>
#include <lwqq/lwdb.h>
#include <ev.h>
#include <stdio.h>
#define INFO_EMBED
#include "info.c"

static struct ev_loop * loop;

typedef struct {
    ev_timer timer;
    LwqqCommand cmd;
}dispatch_t;

static void local_do_dispatch(EV_P_ ev_timer* w,int revents)
{
    dispatch_t *dis = w->data;
    ev_timer_stop(loop, w);
    vp_do(dis->cmd, NULL);
    s_free(dis);
}

static void local_dispatch(LwqqCommand cmd)
{
    dispatch_t* dis = s_malloc0(sizeof(*dis));
    dis->cmd = cmd;
    dis->timer.data = dis;
    ev_timer_init(&dis->timer, local_do_dispatch, 0.1, 0);
    ev_timer_start(loop, &dis->timer);
}

static void input_cb(EV_P_ ev_io* w,int revents)
{
    LwqqClient* lc = w->data;
    char command[30];
    fscanf(stdin, "%s",command);
    if(!strcmp(command,"quit")||!strcmp(command,"q")){
        ev_io_stop(loop, w);
        ev_break(loop, EVBREAK_ALL);
        return;
    }
    if(!strcmp(command,"send")||!strcmp(command,"s")){
        char uin[64];
        char message[2048];
        fscanf(stdin, "%s %s",uin,message);
        lwqq_msg_send_simple(lc, LWQQ_MS_BUDDY_MSG, uin, message);
        return;
    }
    if(!strcmp(command,"who")){
        LwqqBuddy* b;
        LIST_FOREACH(b,&lc->friends,entries){
            printf("[nick:%s \t uin:%s \t mark:%s]\n",b->nick,b->uin,b->markname?:"");
        }
        return;
    }
}

static void poll_msg(LwqqClient* lc)
{
    LwqqRecvMsg *recvmsg,*bak;
    LwqqRecvMsgList* l = lc->msg_list;
    pthread_mutex_lock(&l->mutex);
    if (TAILQ_EMPTY(&l->head)) {
        pthread_mutex_unlock(&l->mutex);
        return;
    }
    recvmsg = TAILQ_FIRST(&l->head);
    TAILQ_FOREACH_SAFE(recvmsg, &l->head, entries, bak){
        TAILQ_REMOVE(&l->head,recvmsg, entries);
        if(lwqq_mt_bits(recvmsg->msg->type) == LWQQ_MT_MESSAGE){
            LwqqMsgMessage* msg = (LwqqMsgMessage*)recvmsg->msg;
            LwqqMsgContent* c;
            TAILQ_FOREACH(c, &msg->content, entries){
                if(c->type == LWQQ_CONTENT_STRING){
                    printf("%s",c->data.str);
                }
            }
            printf("\n");
        }
        lwqq_msg_free(recvmsg->msg);
        s_free(recvmsg);
    }
    pthread_mutex_unlock(&l->mutex);
}

static void poll_lost(LwqqClient* lc)
{
    printf("[lost connection]\n");
    lc->msg_list->poll_close(lc->msg_list);
    exit(0);
}

static LwqqAction act = {
    .poll_msg = poll_msg,
    .poll_lost = poll_lost
};
#ifndef LOOP_EMBED
static void all_qqnumber_got(LwqqClient* lc)
{
    LwdbUserDB* db = lwdb_userdb_new("2501542492", NULL, 0);
    LwqqBuddy* b;
    lwdb_userdb_begin(db);
    LIST_FOREACH(b,&lc->friends,entries){
        lwdb_userdb_insert_buddy_info(db, b);
    }
    lwdb_userdb_commit(db);
    lwdb_userdb_close(db);
}
static void startup(LwqqClient* lc)
{
    LwqqBuddy* b;
    LwqqAsyncEvent* ev;
    LwqqAsyncEvset* set = lwqq_async_evset_new();
    LIST_FOREACH(b,&lc->friends,entries){
        ev = lwqq_info_get_friend_qqnumber(lc, b);
        lwqq_async_evset_add_event(set, ev);
    }
    lwqq_async_add_evset_listener(set, _C_(p,all_qqnumber_got,lc));
}
int main(int argc,char** argv)
{
    LwqqClient* lc = lwqq_client_new("2501542492", "1234567890");
    login_process(lc);
    info_process(lc);
#else
void loop_process(LwqqClient* lc,void (*startup)(LwqqClient* lc))
{
#endif

    //start async process
    LWQQ_SYNC_END(lc);
    loop = ev_loop_new(EVBACKEND_POLL);
    lc->dispatch = local_dispatch;
    lc->action = &act;

    lc->dispatch(_C_(p,startup,lc));

    ev_io io;
    io.data = lc;
    ev_io_init(&io, input_cb, 0, EV_READ);
    ev_io_start(loop, &io);

    ev_run(loop, 0);
    ev_loop_destroy(loop);

#ifndef LOOP_EMBED
    logout_process(lc);
#endif
}
