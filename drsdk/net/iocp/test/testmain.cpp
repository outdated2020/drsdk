#include <iostream>

#include "SelectorIOCP.h"
#include "doctest.h"


#define DOCTEST_CONFIG_IMPLEMENT

int main(int argc, char** argv)
{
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
TEST_CASE("check init")
{
	SelectorIOCP iocp;
	CHECK(iocp.Start() != 0);
	CHECK(iocp.Stop() != 0);
	CHECK(iocp.Uninit() != 0);

	CHECK(iocp.Init() == 0);
	CHECK(iocp.Start() == 0);
	CHECK(iocp.Stop() == 0);
	CHECK(iocp.Uninit() == 0);
}

TEST_CASE("check listen")
{
	SelectorIOCP iocp;
	CHECK(iocp.Init() == 0);
	CHECK(iocp.Start() == 0);
	auto listenPort = iocp.Listen("0", 8888, 10000, true);
	CHECK(listenPort > 0);
	
	CHECK(iocp.Listen("0", listenPort, 10000, false) < 0);
	CHECK(iocp.Listen("0", listenPort, 10000, true) > 0);
	CHECK(iocp.Stop() == 0);
	CHECK(iocp.Uninit() == 0);
}

TEST_CASE("check connect")
{
	SelectorIOCP iocp;
	CHECK(iocp.Init() == 0);
	CHECK(iocp.Start() == 0);
	auto listenPort = iocp.Listen("0", 8888, 10000, true);
	CHECK(listenPort > 0);

	auto handle = iocp.Connect("127.0.0.1", listenPort);
	CHECK(handle != nullptr);
	iocp.CloseConnect(handle);
	CHECK(iocp.Stop() == 0);
	CHECK(iocp.Uninit() == 0);
}

#endif