#include <iostream>

#include "TcpSock.h"
#include "UdpSock.h"
#include "SelectorIOCP.h"
#include "doctest.h"


#define DOCTEST_CONFIG_IMPLEMENT


int main(int argc, char** argv)
{
	auto log = DRLog::get_instance();
	auto ret = log->init("E:/sdk/drsdk/net/iocp/test/build/Debug/my.log", 0, 0, 10 * 1024 * 1024, 8192, 50000000, 1000);
#ifdef _WIN32
	doctest::Context context;

	// !!! THIS IS JUST AN EXAMPLE SHOWING HOW DEFAULTS/OVERRIDES ARE SET !!!

	// defaults
	context.addFilter("test-case-exclude", "*math*"); // exclude test cases with "math" in the name
	context.setOption("rand-seed", 324);              // if order-by is set to "rand" use this seed
	context.setOption("order-by", "file");            // sort the test cases by file and line

	context.applyCommandLine(argc, argv);

	// overrides
	context.setOption("no-breaks", true); // don't break in the debugger when assertions fail

	int res = context.run(); // run queries, or run tests unless --no-run is specified

	if (context.shouldExit()) // important - query flags (and --exit) rely on the user doing this
		return res;          // propagate the result of the tests

	context.clearFilters(); // removes all filters added up to this point

	// your program - if the testing framework is integrated in your production code
#else
	std::cout << "Linux not support!" << std::endl;
#endif
	std::cout << "Please press any key to exit..." << std::endl;
	getchar();
	return 0;
}

#ifdef _WIN32

//TEST_CASE("check tcp listen")
//{
//	TcpSocket tcp;
//	auto listenPort = tcp.Listen("0", 8888, 10000, true, 1);
//	CHECK(listenPort > 0);
//	getchar();
//	CHECK(tcp.CloseSock() == true);
//}

//TEST_CASE("check tcp connect")
//{
//	TcpSocket tcp;
//	auto ret = tcp.Connect("127.0.0.1", 12345, true);
//	getchar();
//	CHECK(ret == 0);
//	tcp.CloseSock();
//	getchar();
//}

//TEST_CASE("check udp listen")
//{
//	UdpSocket udp;
//	auto listenPort = udp.Listen("0", 8888, 10000, true, 1);
//	CHECK(listenPort > 0);
//	getchar();
//	CHECK(udp.CloseSock() == true);
//}

TEST_CASE("check udp listen")
{
	UdpSocket udp;
	CHECK(udp.Bind("0", 8888, 10000, true, 1) > 0);
	CHECK(udp.SendData("127.0.0.1", 12345, "test msg") == true);
	getchar();
	CHECK(udp.CloseSock() == true);
}

#endif