

#include <stdio.h>
#include <stdlib.h>
#include <windows.h>

void delay()
{
    Sleep(50);
}

void loading()
{
    int i;

    printf("\n\n\t\tConnecting To Telecom Server\n\n\t\t");

    for(i = 0; i < 40; i++)
    {
        printf("#");
        fflush(stdout);
        delay();
    }

    printf(" DONE!\n");
    Sleep(700);
}

void line()
{
    printf("\n***********************************************************************\n");
}

void animation()
{
    int i;

    printf("\n\t\tProcessing ");

    for(i = 0; i < 25; i++)
    {
        printf("*");
        fflush(stdout);
        Sleep(60);
    }

    printf(" COMPLETE!\n");
}

int main()
{
    char customerName[100];
    char mobileNumber[20];

    int callMinutes;
    int smsCount;
    float internetGB;

    float callCharge;
    float smsCharge;
    float internetCharge;
    float subtotal;
    float tax;
    float totalBill;

    int choice;

    system("color 0A");

    loading();

    while(1)
    {
        system("cls");

        printf("\n");
        printf("#######################################################################\n");
        printf("#                                                                     #\n");
        printf("#                        TELECOM DASHBOARD                            #\n");
        printf("#                                                                     #\n");
        printf("#######################################################################\n");

        printf("\n");
        printf("1. Generate Telecom Bill\n");
        printf("2. View Recharge Plans\n");
        printf("3. About Developer\n");
        printf("4. Exit Program\n");

        line();

        printf("\nEnter Your Choice : ");
        scanf("%d", &choice);

        switch(choice)
        {
            case 1:

                system("cls");

                printf("\n################ TELECOM BILL GENERATOR ################\n");

                printf("\nEnter Customer Name : ");
                scanf(" %[^\n]", customerName);

                printf("Enter Mobile Number : ");
                scanf("%s", mobileNumber);

                printf("Enter Total Call Minutes : ");
                scanf("%d", &callMinutes);

                printf("Enter Total SMS Used : ");
                scanf("%d", &smsCount);

                printf("Enter Internet Usage (GB) : ");
                scanf("%f", &internetGB);

                animation();

                callCharge = callMinutes * 0.50;
                smsCharge = smsCount * 0.20;
                internetCharge = internetGB * 15.00;

                subtotal = callCharge + smsCharge + internetCharge;

                tax = subtotal * 0.18;

                totalBill = subtotal + tax;

                system("cls");

                printf("\n");
                printf("#######################################################################\n");
                printf("#                                                                     #\n");
                printf("#                       TELECOM BILL                                  #\n");
                printf("#                                                                     #\n");
                printf("#######################################################################\n");

                printf("\nCustomer Name      : %s\n", customerName);
                printf("Mobile Number      : %s\n", mobileNumber);

                line();

                printf("Call Minutes       : %d\n", callMinutes);
                printf("SMS Used           : %d\n", smsCount);
                printf("Internet Used      : %.2f GB\n", internetGB);

                line();

                printf("Call Charges       : Rs %.2f\n", callCharge);
                printf("SMS Charges        : Rs %.2f\n", smsCharge);
                printf("Internet Charges   : Rs %.2f\n", internetCharge);

                line();

                printf("GST Tax (18%%)      : Rs %.2f\n", tax);

                line();

                printf("FINAL BILL         : Rs %.2f\n", totalBill);

                line();

                printf("\n################ THANK YOU ################\n");
                printf("############ DEVELOPED BY CYBERBADFIT ####\n");

                printf("\nPress Enter To Continue...");
                getchar();
                getchar();

                break;

            case 2:

                system("cls");

                printf("\n################ RECHARGE PLANS ################\n");

                line();

                printf("PLAN 1 : Rs 199\n");
                printf("2GB DATA PER DAY\n");
                printf("UNLIMITED CALLING\n");

                line();

                printf("PLAN 2 : Rs 399\n");
                printf("3GB DATA PER DAY\n");
                printf("UNLIMITED CALLING + OTT\n");

                line();

                printf("PLAN 3 : Rs 699\n");
                printf("5GB DATA PER DAY\n");
                printf("GAMING + OTT + 5G ACCESS\n");

                line();

                printf("VIP PLAN : Rs 999\n");
                printf("UNLIMITED INTERNET\n");
                printf("PREMIUM SUPPORT + FULL 5G\n");

                line();

                printf("\nPress Enter To Continue...");
                getchar();
                getchar();

                break;

            case 3:

                system("cls");

                printf("\n################ DEVELOPER INFO ################\n");

                line();

                printf("NAME        : CYBERBADFIT\n");
                printf("LANGUAGE    : C PROGRAMMING\n");
                printf("PROJECT     : TELECOM BILLING SYSTEM\n");
                printf("STYLE       : GEN-Z CONSOLE UI\n");
                printf("VERSION     : 2.0\n");

                line();

                printf("\nKEEP CODING - KEEP HACKING\n");

                printf("\nPress Enter To Continue...");
                getchar();
                getchar();

                break;

            case 4:

                system("cls");

                printf("\nDisconnecting");

                for(int i = 0; i < 20; i++)
                {
                    printf("*");
                    fflush(stdout);
                    Sleep(70);
                }

                printf("\n\nTHANK YOU FOR USING THIS PROGRAM\n");
                printf("DEVELOPED BY CYBERBADFIT\n\n");

                exit(0);

            default:

                printf("\nInvalid Choice! Try Again...\n");
                Sleep(1000);
        }
    }

    return 0;
}