/*---------------------------------------------------------------------------*\
  =========                 |
  \\      /  F ield         | OpenFOAM: The Open Source CFD Toolbox
   \\    /   O peration     | Website:  https://openfoam.org
    \\  /    A nd           | Copyright (C) YEAR OpenFOAM Foundation
     \\/     M anipulation  |
-------------------------------------------------------------------------------
License
    This file is part of OpenFOAM.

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

Description
    Template for use with codeStream.

\*---------------------------------------------------------------------------*/

#include "dictionary.H"
#include "Ostream.H"
#include "Pstream.H"
#include "unitConversion.H"

//{{{ begin codeInclude
#line 5 "/home/openfoam/tutorials/2D_planar_flame/0/H/#codeStream"
#include "fvCFD.H"
//}}} end codeInclude

// * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * //

namespace Foam
{

// * * * * * * * * * * * * * * * Local Functions * * * * * * * * * * * * * * //

//{{{ begin localCode

//}}} end localCode


// * * * * * * * * * * * * * * * Global Functions  * * * * * * * * * * * * * //

extern "C"
{
    void codeStream_c1f191e214f187e23cf6749c50737da2d2e440b7
    (
        Ostream& os,
        const dictionary& dict
    )
    {
//{{{ begin code
        #line 19 "/home/openfoam/tutorials/2D_planar_flame/0/H/#codeStream"
scalar value;

        // Reading cantera data file
        ifstream dataFile(dict.name() + ".dat");
        if (! dataFile.is_open()){
            Info << "WARNING: Data file " + dict.name() + ".dat is not open!" << endl;
        } else {
            dataFile >> value; // skipping x
            Info << value;
            dataFile >> value;
            if (value < 0.) {
                Info << "WARNING: Negative value encountered in " + dict.name() + ".dat: " << value << endl;
                value = 0.;
            }
        }
        Info << "[" << dict.name() << "]: Setting " << value << " at inlet." << endl;
        os << value;
//}}} end code
    }
}


// * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * //

} // End namespace Foam

// ************************************************************************* //

