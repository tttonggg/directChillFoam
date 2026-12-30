======================
Solidification sources
======================

.. contents:: Contents:
  :backlinks: none

This source is designed to model the effect of solidification and melting processes. The isotherm phase change occurs at the melting temperature, :math:`{T_{sol} = T_{liq}}`. The not isotherm phase change occurs between solidus and liquidus temperature, :math:`{T_{sol} < T_{liq}}` respectively. The presence of the solid phase in the flow field is incorporated into the model as a momentum porosity contribution; the energy associated with the phase change is added as an enthalpy contribution. The model generates the field \<name\>:alpha1 which can be visualised to show the melt distribution as a fraction [0-1].

Installation
============

Pre-requisites:  

* A working installation of `OpenFOAM 9 <https://openfoam.org/release/9/>`_.

In the directChillFoam/src/fvModels directory, run:

.. code-block:: console
  
  $ wmake libso

Optional segregation models
===========================

These options are off by default.

.. table:: Options for thermosolutal convection and macrosegregation.
  :widths: auto

  +------------------+-----------------------------------+--------------------------------------------------------------+
  | Switch           | Dictionary                        | Effect when enabled                                          |
  +==================+===================================+==============================================================+
  | liquidBuoyancy   | mushyZoneSourceCoeffs             | Solutal buoyancy uses the liquid concentration instead of    |
  |                  |                                   | the mixture concentration                                    |
  +------------------+-----------------------------------+--------------------------------------------------------------+
  | relativeEnthalpy | mushyZoneSourceCoeffs             | Latent heat is also transported by the relative motion of    |
  |                  |                                   | the liquid and the solid                                     |
  +------------------+-----------------------------------+--------------------------------------------------------------+
  | rigidMush        | constant/transportProperties      | The solid moves at the casting velocity below the coherency  |
  |                  |                                   | liquid fraction g_env, instead of at the mixture velocity    |
  +------------------+-----------------------------------+--------------------------------------------------------------+
  | shrinkage        | mushyZoneSourceCoeffs             | Solidification shrinkage, 1 - rho_liquid/rho_solid. Requires |
  |                  |                                   | rigidMush                                                    |
  +------------------+-----------------------------------+--------------------------------------------------------------+

Solidification shrinkage
------------------------

The solver uses a constant density :math:`{\rho_0}`, so that the flux :math:`{\phi}` represents the mass flux of the mixture. With a casting velocity :math:`{V_c}` and a shrinkage :math:`{\epsilon = 1 - \rho_l/\rho_s}`, the mass flux of the coherent solid and liquid moving together is :math:`{\rho_0 (1 - \epsilon \alpha) V_c}`. The liquid drawn into the mushy zone to feed the shrinkage is therefore the relative flux

.. math::

  \phi_{rel} = \rho_0 \left[U - \left(1 - \epsilon \alpha\right) V_c\right] \cdot S_f

which drives the mushy zone drag, the solute transport and, with relativeEnthalpy, the latent heat transport. In a one-dimensional steady casting without diffusion, this gives the exact mixture concentration

.. math::

  \frac{C}{C_0} = \frac{1}{1 + \epsilon \alpha \left(C_l/C - 1\right)}

The change of the mixture mass with time is neglected. The model is thus valid for steady casting, not for the start-up, in which the sump is still developing.

C++ Classes
===========

.. doxygenclass:: Foam::fv::mushyZoneSource
  :members:

Testing
=======

The unit tests for the fvModels libraries require the Boost libraries (>= 1.69.0). The tests are run in the tests/fvModels/case folder:

.. code-block:: console
  
  $ wmake .. # Build the test executable
  $ blockMesh # Create the mesh for the test case
  $ ./test_mushyZoneSource --log_level=all # Run the tests
