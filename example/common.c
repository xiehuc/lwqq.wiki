
void login_process(LwqqClient* lc)
{
    LWQQ_SYNC_BEGIN(lc);
    //LWQQ_SYNC_END(lc);
    lwqq_log_set_level(4);

    LwqqErrorCode err = LWQQ_EC_OK;
    int login = 1;
    while(login){
        lwqq_login(lc, LWQQ_STATUS_ONLINE, &err);

        char vcode[5] = {0};
        switch(err){
            case LWQQ_EC_LOGIN_NEED_VC:
                lwqq_util_save_img(lc->vc->data, lc->vc->size, "verify.jpg", NULL);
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
}

void logout_process(LwqqClient* lc)
{
    if(lwqq_client_logined(lc))
        lwqq_logout(lc, NULL);
    lwqq_client_free(lc);
}
