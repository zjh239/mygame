### Notes

##### About highlight the mesh
The scene get the mouse coord., get the info of current mesh and also the mesh coord. Then the mesh coord is passed to the rendering side. _There should be three kinds of _

##### Put a texture at click
- When initializing a scene, bind a signal type to a function. When this signal type is detected, it is sent to that function.
- When press q, render a texture that follows the mouse, not just follow the mouse, but also magneted to grid (needs a function to convert precise coord to magnet coord).
- The texture pos is its upper left corner but we would hope to use the lower left maybe? Also the size of the texture needs to be considerred, since it affects how the tiles are aligned.

- On click: get the mesh id, send a signal that contains house type, create a house entity that contains texture, position, create walker, consume food.
The texture position needs to be carefully adjusted.

##### Game logic of the building

##### About loading texture

We can use `toml` file to store the texture list.
