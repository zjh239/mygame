### Notes

##### About highlight the mesh
The scene get the mouse coord., get the info of current mesh and also the mesh coord. Then the mesh coord is passed to the rendering side.

##### Put a texture at click
When initializing a scene, bind a signal type to a function. When this signal type is detected, it is sent to that function.
On click: get the mesh id, send a signal that contains house type, create a house entity that contains texture, position, create walker, consume food.

##### Game logic of the building

##### About loading texture

We can use `toml` file to store the texture list.
