============
Solute model
============

.. contents:: Contents:
  :backlinks: none

The implementation of the solute model as an OpenFOAM class. The liquid concentration field is updated by the correct() function using either the lever rule with a constant partition coefficient (complete mixing in both phases; not the Scheil model), or an interpolation table.

Installation
============

Pre-requisite:  

* A working installation of `OpenFOAM 9 <https://openfoam.org/release/9/>`_.

In the directChillFoam/applications/solver/heatTransfer/directChillFoam/multicomponentAlloy/soluteModel directory, run:

.. code-block:: console
  
  $ wmake libso

Nomenclature
============

.. table:: Variables used by the solute model class.
  :widths: auto

  +-----------------+--------------------------------------------------+
  | Variable        | Description                                      |
  +=================+==================================================+
  | D_l             | Liquid mass diffusion coefficient                |
  +-----------------+--------------------------------------------------+
  | k_p             | Partition coefficient                            |
  +-----------------+--------------------------------------------------+
  | C0              | Initial concentration                            |
  +-----------------+--------------------------------------------------+
  | Ceut            | Eutectic concentration                           |
  +-----------------+--------------------------------------------------+
  | beta            | Solutal expansion coefficient                    |
  +-----------------+--------------------------------------------------+
  | m               | Liquidus slope (optional, default 0)             |
  +-----------------+--------------------------------------------------+

The expansion coefficient and the liquidus slope are per unit of concentration, and must therefore use the same unit as C0 (mass fraction or wt%).

If m is non-zero, the melting curve tStar, which is given for the nominal concentration C0, follows the local concentration C:

.. math::

  T^*(\alpha, C) = \max\left(T^*(\alpha) + m\left[C_l(C, \alpha) - C_l(C_0, \alpha)\right], T_{sol}\right),
  \qquad
  C_l(C, \alpha) = \min\left(\frac{C}{\alpha + (1 - \alpha) k_p}, C_{eut}\right)

If m is zero, the melting curve does not depend on the concentration and the liquid concentration is not limited to Ceut.

C++ Classes
===========

.. doxygenclass:: Foam::soluteModel
  :members:

Testing
=======

The unit tests for the soluteModel libraries require the Boost libraries (>= 1.69.0). The tests are run in the tests/soluteModel/case folder:

.. code-block:: console
  
  $ wmake .. # Build the test executable
  $ blockMesh # Create the mesh for the test case
  $ ./test_soluteModel --log_level=all # Run the tests
