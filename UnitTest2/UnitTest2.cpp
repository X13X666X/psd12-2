#include "pch.h"
#include "CppUnitTest.h"
#include "../psd12.2/FileName.cpp"

using namespace Microsoft::VisualStudio::CppUnitTestFramework;

namespace UnitTest2
{
	TEST_CLASS(UnitTest2)
	{
	public:
		
        TEST_METHOD(TestDijkstraAllDistances)
        {
            int n = 4;
            int m = 4;

            Edge* edges = new Edge[m]
            {
                {1, 2, 3},
                {1, 3, 8},
                {2, 3, 2},
                {3, 4, 5}
            };

            long long* dist = new long long[n + 1];

            dijkstra(n, m, edges, 1, dist);

            Assert::AreEqual(0LL, dist[1]);
            Assert::AreEqual(3LL, dist[2]);
            Assert::AreEqual(5LL, dist[3]);
            Assert::AreEqual(10LL, dist[4]);

            delete[] edges;
            delete[] dist;
        }

	};
}
