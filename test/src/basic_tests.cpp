#include "test_base.h"

#include "reffine/ir/op.h"
#include "reffine/pass/printer2.h"

TEST(IREmitterTests, PrintOpDoesNotOverflowIndent)
{
    auto iter = std::make_shared<reffine::SymNode>("t", reffine::types::IDX);
    auto pred = std::make_shared<reffine::Const>(reffine::types::BOOL, 1);
    auto out = std::make_shared<reffine::Const>(reffine::types::INT64, 1);
    auto op = std::make_shared<reffine::Op>(std::vector<reffine::Sym>{iter}, pred,
                                           std::vector<reffine::Expr>{out});
    std::string built;
    EXPECT_NO_THROW({ built = reffine::IRPrinter2::Build(op); });
    EXPECT_NE(built.find('\n'), std::string::npos);
}

TEST(BasicTests, ReduceLoopTest) { aggregate_loop_test(); }
TEST(BasicTests, ReduceOpTest) { aggregate_op_test(); }
TEST(BasicTests, TransformOpTest) { transform_op_test(); }
TEST(BasicTests, NestedOpTest) { nested_op_test(); }
TEST(BasicTests, JoinOpTest) { join_op_test(); }
TEST(BasicTests, MultiDimOpTest) { multidim_op_test(); }
TEST(BasicTests, Z3SolverTest) { z3solver_test(); }

TEST(VectorizeTests, ReduceOpTest) { aggregate_op_test(true); }
TEST(VectorizeTests, TransformOpTest) { transform_op_test(true); }
TEST(VectorizeTests, NestedOpTest) { nested_op_test(true); }
TEST(VectorizeTests, JoinOpTest) { join_op_test(true); }
TEST(VectorizeTests, MultiDimOpTest) { multidim_op_test(true); }

int main(int argc, char **argv)
{
    ::testing::InitGoogleTest(&argc, argv);
    return RUN_ALL_TESTS();
}
