#include <stdio.h>		//电脑环境变量里面的incLude文件夹里面，存在该头文件

int main(int argc, char *argv[])
//int main()
{
//    setbuf(stdout,"outbuf");//将输出流绑定到outbuf上
    // setbuf(stdout,NULL);//puts到输出台上

    //Queue_test();
    fputs_test();
    fwrite_test() ;
    fwrite_bin() ;

    // print_argc(argc, argv);

    // read_device_to_buff();
    // test_point(argc, argv);
    printf("The end of main!\n");
    // fflush(stdout);
    return 0;
}