#include <iostream>

#include "TcpSock.h"
#include "SelectorIOCP.h"
#include "doctest.h"


#define DOCTEST_CONFIG_IMPLEMENT


int main(int argc, char** argv)
{
	auto log = DRLog::get_instance();
	auto ret = log->init("E:/sdk/drsdk/net/iocp/test/build/Debug/my.log", 0);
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
// TEST_CASE("check init")
// {
// 	SelectorIOCP iocp(SOCK_TYPE_TCP);
// 	CHECK(iocp.Start() != 0);
// 	CHECK(iocp.Stop() != 0);
// 	CHECK(iocp.Uninit() != 0);

// 	CHECK(iocp.Init() == 0);
// 	CHECK(iocp.Start() == 0);
// 	CHECK(iocp.Stop() == 0);
// 	CHECK(iocp.Uninit() == 0);
// }

 TEST_CASE("check listen")
 {
 	TcpSocket tcp;
 	auto listenPort = tcp.Listen("0", 8888, 10000, true, 1);
	CHECK(listenPort > 0);
	getchar();
	std::cout << "close sock1" << std::endl;
	tcp.CloseSock();
	std::cout << "close sock2" << std::endl;
	getchar();
 	//CHECK(tcp.CloseSock() == 0);
 }

// TEST_CASE("check connect")
// {
// 	SelectorIOCP iocp(SOCK_TYPE_TCP);
// 	CHECK(iocp.Init() == 0);
// 	CHECK(iocp.Start() == 0);
// 	auto listenPort = iocp.Listen("0", 8888, 10000, true);
// 	CHECK(listenPort > 0);

// 	auto handle = iocp.Connect("127.0.0.1", listenPort);
// 	CHECK(handle != nullptr);
// 	iocp.CloseConnect(handle);
// 	CHECK(iocp.Stop() == 0);
// 	CHECK(iocp.Uninit() == 0);
// }

TEST_CASE("check listen")
{
	TcpSocket tcp;
	auto listenPort = tcp.Listen("0", 8888, true);
	CHECK(listenPort > 0);
	getchar();
}

#endif