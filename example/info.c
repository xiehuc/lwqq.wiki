#include <lwqq/lwqq.h>
#include "common.c"

static void common_error_process(LwqqAsyncEvent* ev)
{
    if(ev->result!=LWQQ_EC_OK){
        printf("get group list failed\n");
    }
}

int main(int argc,char** argv)
{
    LwqqClient* lc = lwqq_client_new("2501542492", "1234567890");
    login_process(lc);

    LwqqAsyncEvent* ev = NULL;
    ev = lwqq_info_get_friends_info(lc, NULL, NULL);
    if(ev->result != LWQQ_EC_OK){
        if(ev->result == LWQQ_EC_HASH_WRONG){
            printf("hash wrong\n");
            exit(0);
        }else{
            printf("could not get friends info\n");
            exit(-1);
        }
    }
    lwqq_async_event_finish(ev);

    ev = lwqq_info_get_group_name_list(lc, NULL);
    lwqq_async_add_event_listener(ev, _C_(p,common_error_process,ev));
    ev = lwqq_info_get_discu_name_list(lc);
    lwqq_async_add_event_listener(ev, _C_(p,common_error_process,ev));

    LwqqRecvMsgList *l = lc->msg_list;
    l->poll_msg(l,0);

    while(1){
        LwqqRecvMsg *recvmsg;
        pthread_mutex_lock(&l->mutex);
        if (TAILQ_EMPTY(&l->head)) {
            /* No message now, wait 100ms */
            pthread_mutex_unlock(&l->mutex);
            usleep(100000);
            continue;
        }
        recvmsg = TAILQ_FIRST(&l->head);
        TAILQ_REMOVE(&l->head,recvmsg, entries);
        pthread_mutex_unlock(&l->mutex);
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
    }

    logout_process(lc);
}
