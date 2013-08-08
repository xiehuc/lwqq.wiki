#include <lwqq/lwqq.h>

#ifdef LOGIN_EMBED
void login_process(LwqqClient* lc)
{
#else
int main(int argc,char * argv)
{
    LwqqClient* lc = lwqq_client_new("2501542492", "1234567890");
#endif
    LWQQ_SYNC_BEGIN(lc);
    //LWQQ_SYNC_END(lc);
    lwqq_log_set_level(4);

    LwqqErrorCode err = LWQQ_EC_OK;
    int login = 1;
    while(login){
        err = 0;
        lwqq_login(lc, LWQQ_STATUS_ONLINE, &err);

        char vcode[5] = {0};
        switch(err){
            case LWQQ_EC_LOGIN_NEED_VC:
                lwqq_util_save_img(lc->vc->data, lc->vc->size, "verify.jpg", NULL);
                system("xdg-open verify.jpg");
                printf("Input Verify:");
                scanf("%s",vcode);
                lc->vc->str = s_strdup(vcode);
                break;
            case LWQQ_EC_OK:
                printf("login successful\n");
                login = 0;
                break;
            default:
                printf("login failed\n");
                login = 0;
                break;
        }
    }

#ifdef LOGIN_EMBED
}
void logout_process(LwqqClient* lc)
{
#endif
    if(lwqq_client_logined(lc))
        lwqq_logout(lc, NULL);
    lwqq_client_free(lc);
}
