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
#line 5 "/home/openfoam/tutorials/2D_planar_flame/0/U/#codeStream"
#include "fvCFD.H"
        #include <vector>
        #include "flame_cpp_funcs.H"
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
    void codeStream_f20033d83d59ba8f6a67b82e384f3ea76d684bd6
    (
        Ostream& os,
        const dictionary& dict
    )
    {
//{{{ begin code
        #line 23 "/home/openfoam/tutorials/2D_planar_flame/0/U/#codeStream"
const IOdictionary& d = static_cast<const IOdictionary&>(dict);
        const fvMesh& mesh = refCast<const fvMesh>(d.db());
        vectorField Y(mesh.nCells(), vector(0., 0., 0.));

        // Reading cantera data file
        std::vector<float> xc, Yc;
        read_2_column_data_file(dict.name()+".dat", xc, Yc);

        // initial perturbation: dr = A*sin(f*alpha)
        const float A_perturb = dict.lookupOrDefault<float>("amplitude", xc[xc.size()-1]/500); // [m] - amplitude of the perturbation
        const float f_perturb = dict.lookupOrDefault<float>("frequency", 0); // [-] - frequency of the perturbation
        const float Lx = dict.lookupOrDefault<float>("Lx", 0); // [m] - domain length
        const float Ly = dict.lookupOrDefault<float>("Ly", 1); // [m] - domain width
        const float x_front = dict.lookupOrDefault<float>("frontCoordinate", Lx/2); // [x] - Cantera data coordinate which will be mapped to center of the domain in OpenFOAM
        // Interpolating this data on the mesh
        forAll(Y, i)
        {
            const float y = mesh.C()[i][1];
            const float dx_perturb = A_perturb*sin(f_perturb*2*Foam::constant::mathematical::pi*y/Ly); // initial perturbation
            const float x = mesh.C()[i][0] - Lx/2 + x_front - dx_perturb;

            float Umag = interpolate(xc, Yc, x);
            Y[i] = vector(Umag,0,0);
            // Info << "data_x=" << x << ", OF_x=" << mesh.C()[i][0] << ": " << Y[i] << endl;
        }

        os << Y;
//}}} end code
    }
}


// * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * //

} // End namespace Foam

// ************************************************************************* //

