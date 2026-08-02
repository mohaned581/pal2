/*---------------------------------------------------------------------------*\
  =========                 |
  \\      /  F ield         | DLBFoam: Dynamic Load Balancing
   \\    /   O peration     | for fast reactive simulations
    \\  /    A nd           |
     \\/     M anipulation  | 2022, Aalto University, Finland
-------------------------------------------------------------------------------
License
    This file is part of DLBFoam library, derived from OpenFOAM.

    https://github.com/Aalto-CFD/DLBFoam

    OpenFOAM is free software: you can redistribute it and/or modify it
    under the terms of the GNU General Public License as published by
    the Free Software Foundation, either version 3 of the License, or
    (at your option) any later version.

    OpenFOAM is distributed in the hope that it will be useful, but WITHOUT
    ANY WARRANTY; without even the implied warranty of MERCHANTABILITY or
    FITNESS FOR A PARTICULAR PURPOSE.  See the GNU General Public License
    for more details.

    You should have received a copy of the GNU General Public License
    along with OpenFOAM.  If not, see <http://www.gnu.org/licenses/>.

\*---------------------------------------------------------------------------*/

#define chemistryModelCppTest 0
#define loadBalancedChemistryModelCppTest 1
#define loadBalanced_pyJacChemistryModelCppTest 2

#include "makeChemistrySolver.H"
#if loadBalanced_pyJacChemistryModelCppTest == loadBalancedChemistryModelCppTest
    #include "loadBalanced_pyJacChemistryModel.H"
#elif loadBalanced_pyJacChemistryModelCppTest == loadBalanced_pyJacChemistryModelCppTest
    #include "loadBalanced_pyJacChemistryModel.H"
#else
    #include "loadBalanced_pyJac.H"
#endif
#include "ode_pyJac.H"

#include "typedefThermo.H"

#include "specie.H"

#include "thermo.H"

// EoS
#include "perfectGas.H"

// Thermo
#include "janafThermo.H"
#include "sensibleEnthalpy.H"

// Transport
#include "logPolynomialTransport.H"

// * * * * * * * * * * * * * * * Global Functions  * * * * * * * * * * * * * //

extern "C"
{
    // dynamicCode:
    // SHA1 = a65d25901cfdf633ce22864fcd5f32f1de019ae0
    //
    // Unique function name that can be checked if the correct library version
    // has been loaded
    void ode_pyJac_loadBalanced_pyJac_logPolynomial_janaf_perfectGas_specie___sensibleEnthalpy____a65d25901cfdf633ce22864fcd5f32f1de019ae0(bool load)
    {
        if (load)
        {
            // code that can be explicitly executed after loading
        }
        else
        {
            // code that can be explicitly executed before unloading
        }
    }
}


// * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * //

#define ThermoPhysics                                                          \
    logPolynomialTransportsensibleEnthalpyjanafThermoperfectGasspecie


namespace Foam
{
    typedefThermo
    (
        logPolynomialTransport,
        sensibleEnthalpy,
        janafThermo,
        perfectGas,
        specie
    );

    #if loadBalanced_pyJacChemistryModelCppTest == loadBalanced_pyJacChemistryModelCppTest
    defineChemistrySolver(chemistryModel, ThermoPhysics);
    makeChemistrySolver(ode_pyJac, chemistryModel, ThermoPhysics);
    defineChemistrySolver(loadBalancedChemistryModel, ThermoPhysics);
    makeChemistrySolver(ode_pyJac, loadBalancedChemistryModel, ThermoPhysics);
    defineChemistrySolver(loadBalanced_pyJacChemistryModel, ThermoPhysics);
    makeChemistrySolver(ode_pyJac, loadBalanced_pyJacChemistryModel, ThermoPhysics);
    #elif loadBalanced_pyJacChemistryModelCppTest == loadBalancedChemistryModelCppTest
    defineChemistrySolver(chemistryModel, ThermoPhysics);
    makeChemistrySolver(ode_pyJac, chemistryModel, ThermoPhysics);
    defineChemistrySolver(loadBalancedChemistryModel, ThermoPhysics);
    makeChemistrySolver(ode_pyJac, loadBalancedChemistryModel, ThermoPhysics);
    #elif loadBalanced_pyJacCppTest == chemistryModelCppTest
    defineChemistrySolver(chemistryModel, ThermoPhysics);
    makeChemistrySolver(ode_pyJac, chemistryModel, ThermoPhysics);
    #else
    defineChemistrySolver(loadBalanced_pyJac, ThermoPhysics);
    makeChemistrySolver(ode_pyJac, loadBalanced_pyJac, ThermoPhysics);
    #endif
}



#if loadBalanced_pyJacCppTest == chemistryModelCppTest

#include "makeChemistryReductionMethod.H"

namespace Foam
{
    defineChemistryReductionMethod(nullArg, ThermoPhysics);
}

#include "noChemistryReduction.H"
#include "DAC.H"
#include "DRG.H"
#include "DRGEP.H"
#include "EFA.H"
#include "PFA.H"

namespace Foam
{
    makeChemistryReductionMethod(none, ThermoPhysics);
    makeChemistryReductionMethod(DAC, ThermoPhysics);
    makeChemistryReductionMethod(DRG, ThermoPhysics);
    makeChemistryReductionMethod(DRGEP, ThermoPhysics);
    makeChemistryReductionMethod(EFA, ThermoPhysics);
    makeChemistryReductionMethod(PFA, ThermoPhysics);
}

#endif


// * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * //

#include "makeReaction.H"

#include "ArrheniusReactionRate.H"
#include "LandauTellerReactionRate.H"
#include "thirdBodyArrheniusReactionRate.H"

#include "JanevReactionRate.H"
#include "powerSeriesReactionRate.H"

#include "LangmuirHinshelwoodReactionRate.H"
#include "MichaelisMentenReactionRate.H"

#include "ChemicallyActivatedReactionRate.H"
#include "FallOffReactionRate.H"

#include "LindemannFallOffFunction.H"
#include "SRIFallOffFunction.H"
#include "TroeFallOffFunction.H"

namespace Foam
{
    defineReaction(nullArg, ThermoPhysics);

    makeIRNReactions(ArrheniusReactionRate, ThermoPhysics);
    makeIRNReactions(LandauTellerReactionRate, ThermoPhysics);
    makeIRNReactions(thirdBodyArrheniusReactionRate, ThermoPhysics);
    makeIRReactions(JanevReactionRate, ThermoPhysics);
    makeIRReactions(powerSeriesReactionRate, ThermoPhysics);

    makeIRReactions(LangmuirHinshelwoodReactionRate, ThermoPhysics);
    makeIReactions(MichaelisMentenReactionRate, ThermoPhysics);

    makeIRRPressureDependentReactions
    (
        FallOffReactionRate,
        ArrheniusReactionRate,
        LindemannFallOffFunction,
        ThermoPhysics
    );

    makeIRRPressureDependentReactions
    (
        FallOffReactionRate,
        ArrheniusReactionRate,
        TroeFallOffFunction,
        ThermoPhysics
    );

    makeIRRPressureDependentReactions
    (
        FallOffReactionRate,
        ArrheniusReactionRate,
        SRIFallOffFunction,
        ThermoPhysics
    );

    makeIRRPressureDependentReactions
    (
        ChemicallyActivatedReactionRate,
        ArrheniusReactionRate,
        LindemannFallOffFunction,
        ThermoPhysics
    );

    makeIRRPressureDependentReactions
    (
        ChemicallyActivatedReactionRate,
        ArrheniusReactionRate,
        TroeFallOffFunction,
        ThermoPhysics
    );

    makeIRRPressureDependentReactions
    (
        ChemicallyActivatedReactionRate,
        ArrheniusReactionRate,
        SRIFallOffFunction,
        ThermoPhysics
    );
}


// * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * //

#include "fluxLimitedLangmuirHinshelwoodReactionRate.H"

namespace Foam
{
    makeGeneralReaction
    (
        IrreversibleReaction,
        fluxLimitedLangmuirHinshelwoodReactionRate,
        ThermoPhysics
    );
}


// ************************************************************************* //

