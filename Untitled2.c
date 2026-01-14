#include <windows.h>
#include <stdio.h>
#include <string.h>
#define id_textbox  1
#define id_vote     2
#define id_results  3
#define cb_pres1  10
#define cb_pres2  11
#define cb_trea1  12
#define cb_trea2  13
#define cb_sec1   14
#define cb_sec2   15
#define file_name "votes.txt"
int votedids[100];
int votedcount = 0;
HBRUSH hbluebrush;
int i;
LRESULT CALLBACK WindowProcedure(HWND, UINT, WPARAM, LPARAM);
int hasvoted(int id);// ya function check krega ka id match krhi ha kisi id sa jo pehly sa stored ha
void addvoter(int id, const char *pres, const char *trea, const char *sec);//ya function nae any waly voter ka id or votr choice file ma dalega
void loadvotedids();//ya function jo log vote krchuky ha unki ids read krk load krega
void showresults(HWND hwnd);// ya gui use krk or file ko comntent read krk final result dikhaega
int WINAPI WinMain(HINSTANCE hinst, HINSTANCE hprevinst, LPSTR args, int ncmdshow)
{
    WNDCLASSW wc = {0};
    MSG msg;
    wc.hbrBackground = (HBRUSH)(COLOR_WINDOW+1);
    wc.hCursor = LoadCursor(NULL, IDC_ARROW);
    wc.hIcon = LoadIcon(NULL, IDI_APPLICATION);
    wc.hInstance = hinst;
    wc.lpszClassName = L"VotingSystem";
    wc.lpfnWndProc = WindowProcedure;
    RegisterClassW(&wc);//yaha classes set hogai
    CreateWindowW(L"VotingSystem", L"Student Voting System",
        WS_OVERLAPPEDWINDOW | WS_VISIBLE,
        300, 150, 500, 450, //ya hamny dimensions set krdi
        NULL, NULL, hinst, NULL);
    loadvotedids();
    while(GetMessage(&msg, NULL, 0, 0))
    {
        TranslateMessage(&msg);//yaha jo  action perform hopa ha wo translate hoga
        DispatchMessage(&msg);//yaha pa wo msg window procedure ko msg bhejega
    }
    return 0;
}
LRESULT CALLBACK WindowProcedure(HWND hwnd, UINT msg, WPARAM wp, LPARAM lp)//ya rha window procedure jo deal krega sary gui waly kamo ko
{
    static HWND htext;
    char buffer[50];
    int id;
    int pres1, pres2, trea1, trea2, sec1, sec2;
    char pres[20], trea[20], sec[20];
    switch(msg)
    {
        case WM_CREATE:
            hbluebrush = CreateSolidBrush(RGB(173,216,230)); // light blue
            CreateWindowW(L"static", L"Enter Student ID:",
                WS_VISIBLE | WS_CHILD,
                40,30,130,25,
                hwnd, NULL, NULL, NULL);
            htext = CreateWindowW(L"edit", L"",
                WS_VISIBLE | WS_CHILD | WS_BORDER,
                180,30,200,25,
                hwnd, (HMENU)id_textbox, NULL, NULL);
            // president
            CreateWindowW(L"static", L"President:",
                WS_VISIBLE | WS_CHILD | SS_LEFT,
                40,90,100,25, hwnd, NULL, NULL, NULL);
            CreateWindowW(L"button", L"Farah", WS_VISIBLE | WS_CHILD | BS_AUTOCHECKBOX,
                180,90,100,25, hwnd, (HMENU)cb_pres1, NULL, NULL);
            CreateWindowW(L"button", L"Mansoor", WS_VISIBLE | WS_CHILD | BS_AUTOCHECKBOX,
                300,90,100,25, hwnd, (HMENU)cb_pres2, NULL, NULL);
            // treasurer
            CreateWindowW(L"static", L"Treasurer:",
                WS_VISIBLE | WS_CHILD | SS_LEFT,
                40,140,100,25, hwnd, NULL, NULL, NULL);
            CreateWindowW(L"button", L"Ayesha", WS_VISIBLE | WS_CHILD | BS_AUTOCHECKBOX,
                180,140,100,25, hwnd, (HMENU)cb_trea1, NULL, NULL);
            CreateWindowW(L"button", L"Rafay", WS_VISIBLE | WS_CHILD | BS_AUTOCHECKBOX,
                300,140,100,25, hwnd, (HMENU)cb_trea2, NULL, NULL);
            // general secretary
            CreateWindowW(L"static", L"General Secretary:",
                WS_VISIBLE | WS_CHILD | SS_LEFT,
                40,190,130,25, hwnd, NULL, NULL, NULL);
            CreateWindowW(L"button", L"Daniyal", WS_VISIBLE | WS_CHILD | BS_AUTOCHECKBOX,
                180,190,100,25, hwnd, (HMENU)cb_sec1, NULL, NULL);
            CreateWindowW(L"button", L"Abiha", WS_VISIBLE | WS_CHILD | BS_AUTOCHECKBOX,
                300,190,100,25, hwnd, (HMENU)cb_sec2, NULL, NULL);
            // buttons
            CreateWindowW(L"button", L"Submit Vote",
                WS_VISIBLE | WS_CHILD | BS_DEFPUSHBUTTON,
                120,260,120,35, hwnd, (HMENU)id_vote, NULL, NULL);
            CreateWindowW(L"button", L"Show Results",
                WS_VISIBLE | WS_CHILD | BS_PUSHBUTTON,
                260,260,120,35, hwnd, (HMENU)id_results, NULL, NULL);
            break;

        case WM_COMMAND:

            if(LOWORD(wp) == id_vote)
            {
                GetWindowTextA(GetDlgItem(hwnd, id_textbox), buffer, 50);//ye woh textbox ha jiska ID = id_textbox hai.
                id = atoi(buffer);// ya buffer ma ae string ko convert krk id ma daldega
                if(id <= 0)
                {
                    MessageBoxW(hwnd, L"Please enter a valid numeric ID!", L"Error", MB_OK | MB_ICONERROR);
                    break;
                }
                if(hasvoted(id))
                {
                    MessageBoxW(hwnd, L"This student has already voted!", L"Duplicate Vote", MB_OK | MB_ICONWARNING);
                    break;
                }
                pres1 = SendMessage(GetDlgItem(hwnd, cb_pres1), BM_GETCHECK,0,0);//ya check krega ka checkboxes ma input ha kia 
                pres2 = SendMessage(GetDlgItem(hwnd, cb_pres2), BM_GETCHECK,0,0);
                trea1 = SendMessage(GetDlgItem(hwnd, cb_trea1), BM_GETCHECK,0,0);
                trea2 = SendMessage(GetDlgItem(hwnd, cb_trea2), BM_GETCHECK,0,0);
                sec1  = SendMessage(GetDlgItem(hwnd, cb_sec1),  BM_GETCHECK,0,0);
                sec2  = SendMessage(GetDlgItem(hwnd, cb_sec2),  BM_GETCHECK,0,0);
                if((!pres1 && !pres2) || (!trea1 && !trea2) || (!sec1 && !sec2))//simple comparisions horha validate krny k lia inputs
                {
                    MessageBoxW(hwnd, L"Please select one candidate for each position!", L"Incomplete", MB_OK | MB_ICONEXCLAMATION);
                    break;
                }
                if((pres1 && pres2) || (trea1 && trea2) || (sec1 && sec2))
                {
                    MessageBoxW(hwnd, L"Select only one candidate per position!", L"Error", MB_OK | MB_ICONERROR);
                    break;
                }
                strcpy(pres, pres1 ? "Farah" : "Mansoor");
                strcpy(trea, trea1 ? "Ayesha" : "Rafay");
                strcpy(sec,  sec1  ? "Daniyal" : "Abiha");
                addvoter(id, pres, trea, sec);
                MessageBoxW(hwnd, L"Vote Recorded Successfully!", L"Success", MB_OK | MB_ICONINFORMATION);
                SetWindowTextA(GetDlgItem(hwnd, id_textbox), "");
                SendMessage(GetDlgItem(hwnd, cb_pres1), BM_SETCHECK,0,0);
                SendMessage(GetDlgItem(hwnd, cb_pres2), BM_SETCHECK,0,0);
                SendMessage(GetDlgItem(hwnd, cb_trea1), BM_SETCHECK,0,0);
                SendMessage(GetDlgItem(hwnd, cb_trea2), BM_SETCHECK,0,0);
                SendMessage(GetDlgItem(hwnd, cb_sec1),  BM_SETCHECK,0,0);
                SendMessage(GetDlgItem(hwnd, cb_sec2),  BM_SETCHECK,0,0);
            }
            else if(LOWORD(wp) == id_results)
            {
                showresults(hwnd);
            }
            break;

        case WM_CTLCOLORBTN:
            SetBkColor((HDC)wp, RGB(173,216,230));
            SetTextColor((HDC)wp, RGB(0,0,0));
            return (LRESULT)hbluebrush;

        case WM_DESTROY:
            DeleteObject(hbluebrush);
            PostQuitMessage(0);
            break;

        default:
            return DefWindowProcW(hwnd,msg,wp,lp);
    }

    return 0;
}

int hasvoted(int id)
{
    for(i=0;i<votedcount;i++)
    {
        if(votedids[i] == id)
            return 1;
    }
    return 0;
}

void addvoter(int id, const char *pres, const char *trea, const char *sec)
{
    FILE *fp;
    if(votedcount < 100)
    {
        votedids[votedcount] = id;
        votedcount++;
    }
    fp = fopen(file_name, "a");
    if(fp)
    {
        fprintf(fp, "%d,%s,%s,%s\n", id, pres, trea, sec);
        fclose(fp);
    }
}
void loadvotedids()
{
    FILE *fp;
    char line[256];
    char *token;
    int id;
    char idstr[30];
    fp = fopen(file_name, "r");
    if(!fp) return;
    while(fgets(line, sizeof(line), fp) != NULL)
    {
        int len = strlen(line);
        if(len>0 && (line[len-1]=='\n'||line[len-1]=='\r')) line[len-1]='\0';

        token = strtok(line,",");
        if(!token) continue;
        strncpy(idstr, token, sizeof(idstr)-1);
        id = atoi(idstr);

        if(id>0 && votedcount<100)
        {
            int found =0;
            for(i=0;i<votedcount;i++)
            {
                if(votedids[i] == id){ found=1; break; }
            }
            if(!found)
            {
                votedids[votedcount] = id;
                votedcount++;
            }
        }
    }
    fclose(fp);
}

void showresults(HWND hwnd)
{
    FILE *fp;
    int presfarah=0, presmansoor=0;
    int treaayesha=0, trearafay=0;
    int secdaniyal=0, secabiha=0;
    char line[256];
    char *token;
    char p[60], t[60], s[60];
    char results[512];
    fp = fopen(file_name, "r");
    if(!fp)
    {
        MessageBoxW(hwnd, L"No votes recorded yet.", L"Results", MB_OK | MB_ICONINFORMATION);
        return;
    }
    while(fgets(line, sizeof(line), fp)!=NULL)
    {
        int len = strlen(line);
        if(len>0 && (line[len-1]=='\n'||line[len-1]=='\r')) line[len-1]='\0';
        token = strtok(line,",");
        if(!token) continue;
        token = strtok(NULL,","); if(token) strcpy(p, token); else continue;
        token = strtok(NULL,","); if(token) strcpy(t, token); else continue;
        token = strtok(NULL,"\n"); if(token) strcpy(s, token); else continue;
        if(strcmp(p,"Farah")==0) presfarah++;// count horhy votes ab
        else if(strcmp(p,"Mansoor")==0) presmansoor++;
        if(strcmp(t,"Ayesha")==0) treaayesha++;
        else if(strcmp(t,"Rafay")==0) trearafay++;
        if(strcmp(s,"Daniyal")==0) secdaniyal++;
        else if(strcmp(s,"Abiha")==0) secabiha++;
    }
    fclose(fp);
    sprintf(results,//file sa read krk tayar krega msg box ma show krny ka lia 
        " Current Vote Results:\n\n"
        "President:\n  Farah: %d\n  Mansoor: %d\n\n"
        "Treasurer:\n  Ayesha: %d\n  Rafay: %d\n\n"
        "General Secretary:\n  Daniyal: %d\n  Abiha: %d",
        presfarah, presmansoor, treaayesha, trearafay, secdaniyal, secabiha);
    MessageBoxA(hwnd, results, "Voting Results", MB_OK | MB_ICONINFORMATION);
}

