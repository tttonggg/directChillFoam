/*---------------------------------------------------------------------------*\
Application
    test_soluteModel

Description
    Unit testing for soluteModel.

Author
    Bruno Lebon

\*---------------------------------------------------------------------------*/

#define BOOST_TEST_MODULE Check_soluteModel
#include <boost/test/included/unit_test.hpp>

#include "fvCFD.H"
#include "dynamicFvMesh.H"
#include "multicomponentAlloy.H"
#include "fluidThermo.H"

namespace utf = boost::unit_test;

// * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * //

struct F
{
    F()
        : argc(utf::framework::master_test_suite().argc),
          argv(utf::framework::master_test_suite().argv)
    {
        BOOST_TEST_MESSAGE("\nStarting soluteModel tests\n");
    }

    ~F()
    {
        Info << "\nEnd\n" << endl;
    }

    public:
    int argc;
    char **argv;
};

BOOST_FIXTURE_TEST_SUITE(ChecksoluteModel, F);

    BOOST_AUTO_TEST_CASE(CheckIfsoluteModelHasBeenRead)
    {       
        #include "setRootCaseLists.H"
        #include "createTime.H"
        #include "createDynamicFvMesh.H"
        #include "createFields.H"
        
        BOOST_TEST_MESSAGE("-- Checking if solute model has been created");
        BOOST_REQUIRE_EQUAL(alloy.name(), "alloy");

        BOOST_TEST_MESSAGE("-- Checking if C.Cu solute properties were correctly read");
        forAllIter(PtrDictionary<soluteModel>, alloy.solutes(), solute)
        {
            BOOST_REQUIRE_EQUAL(solute().name(), "Cu");
            BOOST_REQUIRE_EQUAL(solute().keyword(), "Cu");
            if (solute().name() == "Cu")
            {
                BOOST_REQUIRE_CLOSE_FRACTION(solute().D_l().value(), 5.66e-09, 1e-9);
                BOOST_REQUIRE_CLOSE_FRACTION(solute().kp().value(), 0.171, 0.001);
                BOOST_REQUIRE_CLOSE_FRACTION(solute().C0().value(), 0.06, 0.01);
                BOOST_REQUIRE_CLOSE_FRACTION(solute().Ceut().value(), 0.32, 0.01);
                BOOST_REQUIRE_CLOSE_FRACTION(solute().beta().value(), -7.3e-3, 0.001);
            }
        }
    }

    BOOST_AUTO_TEST_CASE(CheckLeverRuleAndMeltingCurveShift)
    {
        #include "setRootCaseLists.H"
        #include "createTime.H"
        #include "createDynamicFvMesh.H"
        #include "createFields.H"

        forAllIter(PtrDictionary<soluteModel>, alloy.solutes(), iter)
        {
            const soluteModel& solute = iter();
            const scalar kp = solute.kp().value();
            const scalar C0 = solute.C0().value();
            const scalar m = solute.m().value();

            BOOST_TEST_MESSAGE("-- Checking the lever-rule solute balance");
            for (scalar alpha = 0.1; alpha <= 1.0; alpha += 0.1)
            {
                const scalar Cl = solute.Cl(C0, alpha);
                BOOST_CHECK_CLOSE(alpha*Cl + (1 - alpha)*kp*Cl, C0, 1e-9);
            }

            BOOST_TEST_MESSAGE("-- Checking the eutectic limit");
            BOOST_CHECK_CLOSE(solute.Cl(C0, 0), solute.Ceut().value(), 1e-9);

            BOOST_TEST_MESSAGE("-- Checking the melting curve shift");
            BOOST_CHECK_SMALL(solute.dTStar(C0, 0.5), 1e-12);
            BOOST_CHECK_CLOSE(solute.dTStar(C0 - 0.01, 1), -0.01*m, 1e-9);
            // Enrichment lowers the melting curve, more so at low liquid fraction
            BOOST_CHECK_LT(solute.dTStar(C0 + 0.01, 1), 0);
            BOOST_CHECK_LT
            (
                solute.dTStar(C0 + 0.01, 0.5),
                solute.dTStar(C0 + 0.01, 1)
            );
        }
    }

BOOST_AUTO_TEST_SUITE_END();

// ************************************************************************* //
