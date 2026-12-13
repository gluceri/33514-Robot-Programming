Exercise: after looking at Eigen in class you might want to have your own.
In this folder there are some inline light linear algebra kernels.
The function names tell what they do. The ordering is column major (hence you might need to change the formula to get the (r,c) in the matrices.

You might have fun in implementing an Eigen-like interface on top of these kernels.

My suggestion would be to wrap the kernels into a struct, templated by a Scalar, where all the kernels are static. and use Scalar from then on (query-replace float). then in the vec and matrix classes you can "import" the right kernel pool,
with a "using" -- in this way you implement some sort of compile-time static "inheritance/composition"

Then the operations became simple calls to the kernels. Beware that the kernels should be inline to make the compiler unleashing his horses.

Have fun.

After that you might profile our simple code w.r.t. eigen and see how worse (or better?) we are.

Have fun.
